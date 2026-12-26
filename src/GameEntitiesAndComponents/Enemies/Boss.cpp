#include "Boss.h"

Boss::Boss(
	const sf::Texture& texture,
	const Player* player,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	sf::Vector2f zoneOrigin,
	float maxHealth,
	ProjectileData projectileData,
	const std::string& name)
	: Enemy(texture, player, frameSize, hitbox, zoneOrigin, maxHealth, projectileData, name)
{
	resetReactionTimeWhenHit = false;
}

bool Boss::isBoss() const
{
	return true;
}

void Boss::updateTimers(sf::Time dt)
{
	Enemy::updateTimers(dt);

	if (enteredView && mEntranceTimer < entranceDelay)
		mEntranceTimer += dt;
}

void Boss::handleActions()
{
	if (!enteredView || mEntranceTimer < entranceDelay)
		return;

	Enemy::handleActions();
}

SceneNode::CollisionType Boss::getCollisionTypeWith(CollisionGroup otherGroup) const
{
	if (otherGroup == CollisionGroup::Platform)
		return CollisionType::NoCollision;

	return Enemy::getCollisionTypeWith(otherGroup);
}
