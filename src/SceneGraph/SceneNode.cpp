#include "SceneNode.h"

namespace
{
	// Checks if there is a collision between node1 and node2. Return true if it does.
	bool checkCollision(const SceneNode& node1, const SceneNode& node2)
	{
		std::optional foundBounds = node1.getCollisionBounds().findIntersection(node2.getCollisionBounds());
		return foundBounds.has_value();
	}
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

sf::Transform SceneNode::getWorldTransform() const
{
	sf::Transform transform = sf::Transform::Identity;

	for (const SceneNode* node = this; node != nullptr; node = node->mParent)
		transform = node->getTransform() * transform;

	return transform;
}

sf::FloatRect SceneNode::getCollisionBounds() const
{
	return sf::FloatRect();
}

void SceneNode::onCollision(const sf::FloatRect otherBounds, CollisionSide side)
{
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
{}

// Update functions

void SceneNode::update(sf::Time dt)
{
	updateCurrent(dt);
	updateChildren(dt);
}

void SceneNode::updateCurrent(sf::Time dt)
{}

void SceneNode::updateChildren(sf::Time dt)
{
	for (const Ptr& child : mChildren)
		child->update(dt);
}
