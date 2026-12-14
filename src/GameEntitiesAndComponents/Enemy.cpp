#include "Enemy.h"

namespace
{
	void centerRectOn(sf::FloatRect& rect, sf::Vector2f center)
	{
		rect.position.x = center.x - rect.size.x / 2.f;
		rect.position.y = center.y - rect.size.y / 2.f;
	}
}

Enemy::Enemy(
	const sf::Texture& texture, 
	sf::Vector2i frameSize,
	const Player* player,
	sf::FloatRect hitbox,
	sf::Vector2f zoneOrigin,
	sf::Time hitstunDuration, 
	float maxHealth, 
	const std::string& name
)
	: Pawn(texture, frameSize, hitbox, hitstunDuration, maxHealth, name),
	mPlayer(player), patrolCenter(getPosition().x), mZoneOrigin(zoneOrigin)
{
	setZoneOrigin(mZoneOrigin);

	properties.maxMovementSpeed = DEFAULT_ENEMY_MOVEMENT_SPEED;

	addAction(ActionID::MoveLeft, [this]() {
			actionState = ActionState::Moving;
			velocity.x = -properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::MoveRight, [this]() {
			actionState = ActionState::Moving;
			velocity.x = properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::Attack, [this]() {
			actionState = ActionState::Attacking;
			velocity.x = 0;
		}
	);
}

Pawn::Type Enemy::getType() const
{
	return Type::Enemy;
}

bool Enemy::isInPatrolZone() const
{
	return std::abs(getPosition().x - patrolCenter) < patrolRadius;
}

void Enemy::setZoneOrigin(sf::Vector2f origin)
{
	mZoneOrigin = origin;
	
	centerRectOn(mDetectionZone, mZoneOrigin);
	centerRectOn(mPursuitZone, mZoneOrigin);
	centerRectOn(mAttackZone, mZoneOrigin);
}

void Enemy::setDetectionZoneSize(sf::Vector2f size)
{
	mDetectionZone.size = size;
	centerRectOn(mDetectionZone, mZoneOrigin);
}

void Enemy::setPursuitZoneSize(sf::Vector2f size)
{
	mPursuitZone.size = size;
	centerRectOn(mPursuitZone, mZoneOrigin);
}

void Enemy::setAttackZoneSize(sf::Vector2f size)
{
	mAttackZone.size = size;
	centerRectOn(mAttackZone, mZoneOrigin);
}

sf::FloatRect Enemy::getDetectionZone() const
{
	return mDetectionZone;
}

sf::FloatRect Enemy::getPursuitZone() const
{
	return mPursuitZone;
}

sf::FloatRect Enemy::getAttackZone() const
{
	return mAttackZone;
}

bool Enemy::isPlayerInZone(sf::FloatRect zone)
{
	return mPlayer->getCollisionBounds().findIntersection(zone) != std::nullopt;
}

void Enemy::updateBehaviour()
{
	if (mPlayer->actionState == ActionState::Dead)
	{
		mPlayer = nullptr;
		if (isInPatrolZone())
			behaviourState = BehaviourState::Patrol;
		else
			behaviourState = BehaviourState::Return;
	}
	else
	{
		switch (behaviourState)
		{
		case BehaviourState::Patrol:
			if (isPlayerInZone(mDetectionZone))
				behaviourState = BehaviourState::Aggro;

			break;
		case BehaviourState::Return:
			if (isInPatrolZone())
				behaviourState = BehaviourState::Patrol;

			break;
		case BehaviourState::Aggro:
			if (!isPlayerInZone(mPursuitZone))
			{
				if(isInPatrolZone())
					behaviourState = BehaviourState::Patrol;
				else
					behaviourState = BehaviourState::Return;
			}

			if (isPlayerInZone(mAttackZone))
				behaviourState = BehaviourState::Attack;

			break;
		case BehaviourState::Attack:
			if (!isPlayerInZone(mAttackZone) && isAnimationFinished())
			{
				if (isPlayerInZone(mPursuitZone))
					behaviourState = BehaviourState::Aggro;
				else if (isInPatrolZone())
					behaviourState = BehaviourState::Patrol;
				else
					behaviourState = BehaviourState::Return;
			}

			break;
		case BehaviourState::RangedAttack:
			// TBD
			break;
		}
	}
}

void Enemy::handleActions()
{
	// IS NOT FINISHED
}

void Enemy::updateCurrent(sf::Time dt)
{
	Pawn::updateCurrent(dt);

	updateBehaviour();
}
