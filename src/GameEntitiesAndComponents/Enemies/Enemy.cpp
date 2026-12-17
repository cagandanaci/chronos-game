#include "Enemy.h"
#include "Debug.h"

#include <cassert>
#include <cmath>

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
	ProjectileData projectileData,
	const std::string& name)
	: Pawn(texture, frameSize, hitbox, maxHealth, projectileData, name),
	mPlayer(player), mZoneOrigin(zoneOrigin)
{
	collisionGroup = CollisionGroup::Enemy;
	hitstunDuration = DEFAULT_ENEMY_HITSTUN_DURATION;
	attackCooldown = DEFAULT_ENEMY_ATTACK_COOLDOWN;
	properties.maxMovementSpeed = DEFAULT_ENEMY_MOVEMENT_SPEED;
	knockbackVelocity = DEFAULT_ENEMY_KNOCKBACK_VELOCITY;

	addAction(ActionID::MoveLeft, [this]() {
			if (!isGrounded())
				return;
			mActionState = ActionState::Moving;
			velocity.x = -properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::MoveRight, [this]() {
			if (!isGrounded())
				return;
			mActionState = ActionState::Moving;
			velocity.x = properties.maxMovementSpeed;
		}
	);
	addAction(ActionID::Attack, [this]() {
			mActionState = ActionState::Attacking;
			onAttackStart();
			velocity.x = 0;
		}
	);
	addAction(ActionID::Fire, [this]() {
			mActionState = ActionState::Firing;
			onFireStart();
			velocity.x = 0;
		}
	);
}

void Enemy::beginPlayCurrent()
{
	patrolCenter = getPosition().x;
	setZoneOrigin(mZoneOrigin);
	assertZoneRule();
}

Entity::PawnType Enemy::getType() const
{
	return PawnType::Enemy;
}

void Enemy::onCollision(SceneNode& other, CollisionSide side)
{
	Pawn::onCollision(other, side);

	if (mActionState == ActionState::Moving 
		&& getCollisionTypeWith(other) == CollisionType::Block 
		&& (side == CollisionSide::Left || side == CollisionSide::Right))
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
	centerRectOn(mEngageZone, mZoneOrigin);
	centerRectOn(mAttackZone, mZoneOrigin);
	centerRectOn(mRangedZone, mZoneOrigin);
}

void Enemy::setDetectionZoneSize(sf::Vector2f size)
{
	mDetectionZone.size = size;
	centerRectOn(mDetectionZone, mZoneOrigin);
	assertZoneRule();
}

void Enemy::setEngagetZoneSize(sf::Vector2f size)
{
	mEngageZone.size = size;
	centerRectOn(mEngageZone, mZoneOrigin);
	assertZoneRule();
}

void Enemy::setAttackZoneSize(sf::Vector2f size)
{
	mAttackZone.size = size;
	centerRectOn(mAttackZone, mZoneOrigin);
	assertZoneRule();
}

void Enemy::setRangedZoneSize(sf::Vector2f size)
{
	mRangedZone.size = size;
	centerRectOn(mRangedZone, mZoneOrigin);
	assertZoneRule();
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

sf::FloatRect Enemy::getEngagetZone() const
{
	return mEngageZone;
}

sf::FloatRect Enemy::getAttackZone() const
{
	return mAttackZone;
}

sf::FloatRect Enemy::getRangedZone() const
{
	return mRangedZone;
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
	if (isAlive())
		updateBehavior();

	Pawn::updateCurrent(dt);
		
#ifdef _DEBUG

	if (!meleeEnabled && !rangedEnabled)
	{
		setColor(sf::Color::Green);
		DEBUG_LOG_ONCE("Enemy can't attack melee or ranged!");
	}

#endif // _DEBUG

}

void Enemy::updateBehavior()
{
	if (!mPlayer || mPlayer->getActionState() == ActionState::Dead)
	{
		mBehaviorState = BehaviorState::Patrol;
		return;
	}

	switch (mBehaviorState)
	{
	case BehaviorState::Patrol:
		if (isPlayerInZone(mAttackZone) && meleeEnabled)
			mBehaviorState = BehaviorState::Attack;

		else if (isPlayerInSight(mDetectionZone))
		{
			if (rangedEnabled)
				mBehaviorState = BehaviorState::RangedAttack;
			else
				mBehaviorState = BehaviorState::Engage;
		}

		break;
	case BehaviorState::Engage:
		if (!isPlayerInZone(mEngageZone))
			mBehaviorState = BehaviorState::Patrol;

		else if (isPlayerInZone(mAttackZone) && meleeEnabled)
			mBehaviorState = BehaviorState::Attack;

		else if (isPlayerInSight(mRangedZone) && rangedEnabled)
			mBehaviorState = BehaviorState::RangedAttack;

		break;
	case BehaviorState::Attack:
		if (!isPlayerInZone(mAttackZone) && mActionState != ActionState::Attacking)
		{
			if (isPlayerInZone(mEngageZone))
			{
				if (isPlayerInSight(mRangedZone) && rangedEnabled)
					mBehaviorState = BehaviorState::RangedAttack;
				else
					mBehaviorState = BehaviorState::Engage;
			}
			else
				mBehaviorState = BehaviorState::Patrol;
		}

		break;
	case BehaviorState::RangedAttack:
		if (isPlayerInZone(mAttackZone) && meleeEnabled)
			mBehaviorState = BehaviorState::Attack;

		else if (!isPlayerInZone(mRangedZone) && mActionState != ActionState::Firing)
		{
			if (isPlayerInZone(mEngageZone))
				mBehaviorState = BehaviorState::Engage;
			else
				mBehaviorState = BehaviorState::Patrol;
		}

		break;
	}
}

void Enemy::handleActions()
{
	switch (mBehaviorState)
	{
	case BehaviorState::Patrol:
	{	const float distance = patrolCenter - getPosition().x;
		if (!isInPatrolZone() && getFacingDirection() * distance < 0)
			flipFacing(); }

		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		break;
	case BehaviorState::Engage:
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
		setFacingDirection(mPlayer->getPosition().x - getPosition().x);

		if (projectileComp.canFire() && mActionState != ActionState::Firing)
			executeAction(ActionID::Fire);

		break;
	}
}

void Enemy::assertZoneRule() const
{
	assert((mAttackZone.size.x <= mDetectionZone.size.x &&
		mDetectionZone.size.x <= mRangedZone.size.x &&
		mRangedZone.size.x < mEngageZone.size.x) &&
		"Enemy behavior zones' relations aren't consistent in horizontal axis with the rule: Attack Zone <= Detection Zone <= Ranged Zone < EngageZone");

	assert((mAttackZone.size.y <= mDetectionZone.size.y &&
		mDetectionZone.size.y <= mRangedZone.size.y &&
		mRangedZone.size.y < mEngageZone.size.y) &&
		"Enemy behavior zones' relations aren't consistent vertical axis with the rule: Attack Zone <= Detection Zone <= Ranged Zone < EngageZone");
}
