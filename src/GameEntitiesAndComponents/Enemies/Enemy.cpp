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
	const Player* player,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	sf::Vector2f zoneOrigin,
	float maxHealth, 
	const std::string& name
)
	: Pawn(texture, frameSize, hitbox, maxHealth, name),
	mPlayer(player), mZoneOrigin(zoneOrigin)
{
	collisionGroup = CollisionGroup::Enemy;
	hitstunDuration = DEFAULT_ENEMY_HITSTUN_DURATION;
	attackCooldown = DEFAULT_ENEMY_ATTACK_COOLDOWN;
	properties.maxMovementSpeed = DEFAULT_ENEMY_MOVEMENT_SPEED;
	knockbackVelocity = DEFAULT_ENEMY_KNOCKBACK_VELOCITY;

	addAction(ActionID::MoveLeft, [this]() {
			mActionState = ActionState::Moving;
			velocity.x = -properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::MoveRight, [this]() {
			mActionState = ActionState::Moving;
			velocity.x = properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::Attack, [this]() {
			mActionState = ActionState::Attacking;
			mDamageFrames = { 4 };
			velocity.x = 0;
		}
	);
}

void Enemy::beginPlayCurrent()
{
	patrolCenter = getPosition().x;
	setZoneOrigin(mZoneOrigin);
}

Pawn::Type Enemy::getType() const
{
	return Type::Enemy;
}

void Enemy::onCollision(const SceneNode& other, CollisionSide side)
{
	Pawn::onCollision(other, side);

	if (getCollisionTypeWith(other) == CollisionType::Block && (side == CollisionSide::Left || side == CollisionSide::Right))
	{
		flipFacing();
	}
}

Enemy::BehaviorState Enemy::getBehavior() const
{
	return mBehaviorState;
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

sf::FloatRect Enemy::getZoneInWorld(sf::FloatRect zone) const
{
	sf::Transform transform = getWorldTransform();
	transform *= getSpriteTransform();
	return transform.transformRect(zone);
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

bool Enemy::isPlayerInSight(sf::FloatRect zone) const
{
	float distance = mPlayer->getPosition().x - getPosition().x;
	return (distance * getFacingDirection()) >= 0 && isPlayerInZone(zone);
}

bool Enemy::isPlayerInZone(sf::FloatRect zone) const
{
	return mPlayer->getCollisionBounds().findIntersection(getZoneInWorld(zone)).has_value();
}

void Enemy::updateCurrent(sf::Time dt)
{
	updateBehavior();

	Pawn::updateCurrent(dt);
}

void Enemy::updateBehavior()
{
	if (!mPlayer)
		return;

	if (mPlayer->getActionState() == ActionState::Dead)
	{
		if (isInPatrolZone())
			mBehaviorState = BehaviorState::Patrol;
		else
			mBehaviorState = BehaviorState::Return;
	}
	else
	{
		switch (mBehaviorState)
		{
		case BehaviorState::Patrol:
			if (isPlayerInSight(mDetectionZone))
				mBehaviorState = BehaviorState::Aggro;

			if (isPlayerInZone(mAttackZone))
				mBehaviorState = BehaviorState::Attack;
			break;
		case BehaviorState::Return:
			if (isInPatrolZone())
				mBehaviorState = BehaviorState::Patrol;

			if (isPlayerInZone(mAttackZone))
				mBehaviorState = BehaviorState::Attack;

			break;
		case BehaviorState::Aggro:
			if (!isPlayerInSight(mPursuitZone))
			{
				if (isInPatrolZone())
					mBehaviorState = BehaviorState::Patrol;
				else
					mBehaviorState = BehaviorState::Return;
			}

			if (isPlayerInZone(mAttackZone))
				mBehaviorState = BehaviorState::Attack;
			break;
		case BehaviorState::Attack:
			if (!isPlayerInZone(mAttackZone) && mActionState != ActionState::Attacking)
			{
				if (isPlayerInSight(mPursuitZone))
					mBehaviorState = BehaviorState::Aggro;
				else if (isInPatrolZone())
					mBehaviorState = BehaviorState::Patrol;
				else
					mBehaviorState = BehaviorState::Return;
			}

			break;
		case BehaviorState::RangedAttack:
			// TBD
			break;
		}
	}
}

void Enemy::handleActions()
{
	switch (mBehaviorState)
	{
	case BehaviorState::Patrol:
		if (!isInPatrolZone())
			flipFacing();

		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		break;
	case BehaviorState::Return:
		setFacingDirection(patrolCenter - getPosition().x);
		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		break;
	case BehaviorState::Aggro:
		setFacingDirection(mPlayer->getPosition().x - getPosition().x);
		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		break;
	case BehaviorState::Attack:
		if(mActionState != ActionState::Attacking)
			setFacingDirection(mPlayer->getPosition().x - getPosition().x);

		if (canAttack())
			executeAction(ActionID::Attack);

		break;
	case BehaviorState::RangedAttack:
		// TBD
		break;
	}
}