#include "SceneNode.h"

#include <algorithm>
#include <cassert>
#include <utility>

namespace
{
	unsigned int nodeCounter = 0;
}

SceneNode::SceneNode(const std::string& name)
	: name(name), mID(nodeCounter)
{
	++nodeCounter;
}

void SceneNode::attachChild(Ptr child)
{
	child->mParent = this;
	mChildren.push_back(std::move(child));
}

SceneNode::Ptr SceneNode::detachChild(const SceneNode& node)
{
	auto found = std::find_if(mChildren.begin(), mChildren.end(),
		[&](Ptr& p) -> bool { return p.get() == &node; });
	
	assert(found != mChildren.end());

	Ptr result = std::move(*found);
	result->mParent = nullptr;
	mChildren.erase(found);
	return result;
}

unsigned int SceneNode::getID() const
{
	return mID;
}

sf::Transform SceneNode::getWorldTransform() const
{
	sf::Transform transform = sf::Transform::Identity;

	for (const SceneNode* node = this; node != nullptr; node = node->mParent)
		transform = node->getTransform() * transform;

	return transform;
}

sf::Vector2f SceneNode::getWorldPosition() const
{
	return getWorldTransform().transformPoint(getOrigin());
}

sf::FloatRect SceneNode::getCollisionBounds() const
{
	return sf::FloatRect();
}

sf::FloatRect SceneNode::getLastCollisionBounds() const
{
	return getCollisionBounds();
}

SceneNode::CollisionType SceneNode::getCollisionTypeWith(CollisionGroup otherGroup) const
{
	// DefaultNode
	if (collisionGroup == CollisionGroup::DefaultNode || otherGroup == CollisionGroup::DefaultNode)
		return CollisionType::NoCollision;

	// Animation
	if (collisionGroup == CollisionGroup::Animation || otherGroup == CollisionGroup::Animation)
		return CollisionType::NoCollision;

	auto isEnemy = [](CollisionGroup group) {
		return group == CollisionGroup::Enemy || group == CollisionGroup::Boss;
	};

	auto isStatic = [](CollisionGroup group) {
		return group == CollisionGroup::WorldStatic || group == CollisionGroup::Platform;
	};

	// DeadPawn
	if (collisionGroup == CollisionGroup::DeadPawn)
		return isStatic(otherGroup) ? CollisionType::Block : CollisionType::NoCollision;
	if (otherGroup == CollisionGroup::DeadPawn)
		return isStatic(collisionGroup) ? CollisionType::Block : CollisionType::NoCollision;

	// GodMode
	auto overlapsGodMode = [&](CollisionGroup group) {
		return isEnemy(group) || group == CollisionGroup::Upgrade;
	};

	if (collisionGroup == CollisionGroup::GodMode)
		return overlapsGodMode(otherGroup) ? CollisionType::Overlap : CollisionType::NoCollision;
	if (otherGroup == CollisionGroup::GodMode)
		return overlapsGodMode(collisionGroup) ? CollisionType::Overlap : CollisionType::NoCollision;

	// Boss-Platform and Boss-KillZone
	auto ignoresBoss = [](CollisionGroup group) {
		return group == CollisionGroup::Platform || group == CollisionGroup::KillZone;
	};

	if (collisionGroup == CollisionGroup::Boss && ignoresBoss(otherGroup))
		return CollisionType::NoCollision;
	if (otherGroup == CollisionGroup::Boss && ignoresBoss(collisionGroup))
		return CollisionType::NoCollision;

	// Player-Enemy
	if (collisionGroup == CollisionGroup::Player && isEnemy(otherGroup))
		return CollisionType::Overlap;
	if (isEnemy(collisionGroup) && otherGroup == CollisionGroup::Player)
		return CollisionType::Overlap;
	
	// Player-Upgrade
	if (collisionGroup == CollisionGroup::Player && otherGroup == CollisionGroup::Upgrade)
		return CollisionType::Overlap;
	if (collisionGroup == CollisionGroup::Upgrade && otherGroup == CollisionGroup::Player)
		return CollisionType::Overlap;

	// Enemy-Upgrade
	if (isEnemy(collisionGroup) && otherGroup == CollisionGroup::Upgrade)
		return CollisionType::NoCollision;
	if (collisionGroup == CollisionGroup::Upgrade && isEnemy(otherGroup))
		return CollisionType::NoCollision;

	// DetectionZone
	if (collisionGroup == CollisionGroup::DetectionZone)
		return otherGroup == CollisionGroup::Player ? CollisionType::Overlap : CollisionType::NoCollision;
	if (otherGroup == CollisionGroup::DetectionZone)
		return collisionGroup == CollisionGroup::Player ? CollisionType::Overlap : CollisionType::NoCollision;

	auto isPawn = [&](CollisionGroup group) {
		return group == CollisionGroup::Player || isEnemy(group);
	};

	// KillZone
	if (collisionGroup == CollisionGroup::KillZone)
		return isPawn(otherGroup) ? CollisionType::Overlap : CollisionType::NoCollision;
	if (otherGroup == CollisionGroup::KillZone)
		return isPawn(collisionGroup) ? CollisionType::Overlap : CollisionType::NoCollision;

	auto isProjectile = [](CollisionGroup group) {
		return group == CollisionGroup::PlayerProjectile || group == CollisionGroup::EnemyProjectile;
	};

	// Projectile-Shooter's faction
	if (collisionGroup == CollisionGroup::PlayerProjectile && otherGroup == CollisionGroup::Player)
		return CollisionType::NoCollision;
	if (collisionGroup == CollisionGroup::Player && otherGroup == CollisionGroup::PlayerProjectile)
		return CollisionType::NoCollision;
	if (collisionGroup == CollisionGroup::EnemyProjectile && isEnemy(otherGroup))
		return CollisionType::NoCollision;
	if (isEnemy(collisionGroup) && otherGroup == CollisionGroup::EnemyProjectile)
		return CollisionType::NoCollision;

	// Projectile-Upgrade
	if (isProjectile(collisionGroup) && otherGroup == CollisionGroup::Upgrade)
		return CollisionType::NoCollision;
	if (collisionGroup == CollisionGroup::Upgrade && isProjectile(otherGroup))
		return CollisionType::NoCollision;

	// Projectile-Projectile
	if (isProjectile(collisionGroup) && isProjectile(otherGroup))
		return CollisionType::NoCollision;

	// Projectile Rest
	if (isProjectile(collisionGroup) || isProjectile(otherGroup))
		return CollisionType::Overlap;

	if (collisionGroup == CollisionGroup::Upgrade && otherGroup == CollisionGroup::Upgrade)
		return CollisionType::NoCollision;

	// Default
	return CollisionType::Block;
}

SceneNode::CollisionType SceneNode::getCollisionTypeWith(const SceneNode& otherNode) const
{
	return getCollisionTypeWith(otherNode.collisionGroup);
}

void SceneNode::onCollision(SceneNode& other, CollisionSide side, float push)
{
}

void SceneNode::beginPlay()
{
	if (!mBegunPlay)
	{
		beginPlayCurrent();
		mBegunPlay = true;
	}
	
	beginPlayChildren();
}

void SceneNode::beginPlayCurrent()
{
}

void SceneNode::beginPlayChildren()
{
	for (const Ptr& child : mChildren)
		child->beginPlay();
}

// Update functions


void SceneNode::update(sf::Time dt)
{
	updateCurrent(dt);
	updateChildren(dt);
}

void SceneNode::updateCurrent(sf::Time dt)
{
}

void SceneNode::updateChildren(sf::Time dt)
{
	for (const Ptr& child : mChildren)
		child->update(dt);
}

// Draw functions

void SceneNode::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();

	drawCurrent(target, states);

	for (const Ptr& child : mChildren)
		child->draw(target, states);
}

void SceneNode::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
}