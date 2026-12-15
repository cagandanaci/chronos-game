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
	sf::Time hitstunDuration,
	float maxHealth,
	const std::string& name
)
	: Pawn(texture, frameSize, hitbox, hitstunDuration, maxHealth, name),
	mPlayer(player), mZoneOrigin(zoneOrigin)
{
	collisionGroup = CollisionGroup::Enemy;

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

	if (getCollisionTypeWith(other) == CollisionType::Block &&
		(side == CollisionSide::Left || side == CollisionSide::Right))
	{
		flipFacing();
	}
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

bool Enemy::isPlayerInZone(sf::FloatRect zone) const
{
	return mPlayer->getCollisionBounds().findIntersection(getZoneInWorld(zone)) != std::nullopt;
}

void Enemy::updateCurrent(sf::Time dt)
{
	updateBehavior();

	Pawn::updateCurrent(dt);
}

void Enemy::updateBehavior()
{
	if (mPlayer->actionState == ActionState::Dead)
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
			if (isPlayerInZone(mDetectionZone))
				mBehaviorState = BehaviorState::Aggro;

			break;
		case BehaviorState::Return:
			if (isInPatrolZone())
				mBehaviorState = BehaviorState::Patrol;

			break;
		case BehaviorState::Aggro:
			if (!isPlayerInZone(mPursuitZone))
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
			if (!isPlayerInZone(mAttackZone) && isAnimationFinished())
			{
				if (isPlayerInZone(mPursuitZone))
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

		std::cout << "Returning\n";
		break;
	case BehaviorState::Aggro:
		setFacingDirection(mPlayer->getPosition().x - getPosition().x);
		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		std::cout << "Aggroing\n";
		break;
	case BehaviorState::Attack:
		setFacingDirection(mPlayer->getPosition().x - getPosition().x);
		executeAction(ActionID::Attack);

		std::cout << "Attacking\n";
		break;
	case BehaviorState::RangedAttack:
		// TBD
		break;
	}
}

TestEnemy::TestEnemy(
	const sf::Texture& texture,
	const Player* player,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	sf::Vector2f zoneOrigin,
	sf::Time hitstunDuration,
	float maxHealth,
	const std::string& name)
	: Enemy(texture, player, frameSize, hitbox, zoneOrigin, hitstunDuration, maxHealth, name)
{
	mDamagebox = { { 26.f, 48.f },{ 86.f, 80.f } };
	mDamageFrames = { 4 };

	addAnimationClip(AnimID::Walk, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(AnimID::Attack, AnimationClip(1, 5, sf::seconds(0.1f), false));
}

void TestEnemy::updateAnimations()
{
	if (actionState == ActionState::Moving)
		playAnimation(AnimID::Walk);

	if (actionState == ActionState::Attacking)
	{
		playAnimation(AnimID::Attack, isAnimationFinished());
	}
}