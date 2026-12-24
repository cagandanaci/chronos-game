#include "Enemy.h"
#include "Debug.h"

#include <algorithm>
#include <cassert>
#include <cmath>

namespace
{
	// Draws every visible pixel of the texture in white, keeping its transparency.
	constexpr std::string_view HIT_FLASH_SHADER = R"(
		uniform sampler2D texture;

		void main()
		{
			vec4 pixel = texture2D(texture, gl_TexCoord[0].xy);
			gl_FragColor = vec4(1.0, 1.0, 1.0, pixel.a * gl_Color.a);
		}
	)";

	// Returns the hit flash shader, loaded on the first call. Returns nullptr if shaders aren't available.
	const sf::Shader* getHitFlashShader()
	{
		static sf::Shader shader;
		static const bool loaded = [] {
			if (!sf::Shader::isAvailable() || !shader.loadFromMemory(HIT_FLASH_SHADER, sf::Shader::Type::Fragment))
				return false;
			shader.setUniform("texture", sf::Shader::CurrentTexture);
			return true;
		}();

		return loaded ? &shader : nullptr;
	}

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
	const std::string& name,
	bool isBoss)
	: Pawn(texture, frameSize, hitbox, maxHealth, projectileData, name),
	mPlayer(player), mZoneOrigin(zoneOrigin), mIsBoss(isBoss)
{
	collisionGroup = CollisionGroup::Enemy;
	hitstun = DEFAULT_ENEMY_HITSTUN_DURATION;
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
	addAction(ActionID::RaiseShield, [this]() {
			mActionState = hasShieldRaiseAnimation ? ActionState::RaisingShield : ActionState::Shielded;
			velocity.x = 0;
		}
	);
	// The jump sets the velocity once. The enemy does nothing else until it lands.
	addAction(ActionID::Jump, [this]() {
			if (!isGrounded())
				return;

#ifdef _DEBUG

			if (mJumpVelocityX == 0.f)
				DEBUG_LOG_ONCE("The x jump velocity is zero.");

#endif // _DEBUG

			mActionState = ActionState::Jumping;
			velocity.y = -properties.jumpingSpeed;
			velocity.x = mJumpVelocityX;
		}
	);
}

void Enemy::beginPlayCurrent()
{
	patrolCenter = getPosition();
	mShieldReactionTimer = shieldReactionTime;
	mShieldLowerTimer = shieldLowerTime;
	mBodyTimer = bodyDuration;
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

void Enemy::takeDamage(float damage, SceneNode& causer, sf::Vector2f knockbackVelocity)
{
	Pawn::takeDamage(damage, causer, knockbackVelocity);

	// Only a hit that got through makes the enemy flash white, not a blocked hit or one taken while invincible.
	if (mActionState == ActionState::Hurt || mActionState == ActionState::Dead)
		mHitColorTimer = hitColorTime;
}

void Enemy::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (mHitColorTimer > sf::Time::Zero)
		states.shader = getHitFlashShader();

	Pawn::drawCurrent(target, states);
}

Enemy::BehaviorState Enemy::getBehavior() const
{
	return mBehaviorState;
}

bool Enemy::isMarkedForRemoval() const
{
	return mMarkedForRemoval;
}

bool Enemy::isInPatrolZone() const
{
	return std::abs(getPosition().x - patrolCenter.x) < patrolRadius;
}

void Enemy::setZoneOrigin(sf::Vector2f origin)
{
	mZoneOrigin = origin;

	centerRectOn(mDetectionZone, mZoneOrigin);
	centerRectOn(mEngageZone, mZoneOrigin);
	centerRectOn(mAttackZone, mZoneOrigin);
	centerRectOn(mShieldZone, mZoneOrigin);
	centerRectOn(mRangedZone, mZoneOrigin);
}

void Enemy::setDetectionZoneSize(sf::Vector2f size)
{
	mDetectionZone.size = size;
	centerRectOn(mDetectionZone, mZoneOrigin);
	assertZoneRule();
}

void Enemy::setEngageZoneSize(sf::Vector2f size)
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

void Enemy::setShieldZoneSize(sf::Vector2f size)
{
	mShieldZone.size = size;
	centerRectOn(mShieldZone, mZoneOrigin);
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

sf::FloatRect Enemy::getEngageZone() const
{
	return mEngageZone;
}

sf::FloatRect Enemy::getAttackZone() const
{
	return mAttackZone;
}

sf::FloatRect Enemy::getShieldZone() const
{
	return mShieldZone;
}

sf::FloatRect Enemy::getRangedZone() const
{
	return mRangedZone;
}

void Enemy::updateLedgeAhead(const std::vector<SceneNode*>& floors)
{
	mLedgeAhead = false;

	if (!isGrounded())
		return;

	// The sprite's transform flips with the facing, so the front is always the right side of the hitbox.
	const sf::FloatRect hitbox = getHitbox();
	const sf::FloatRect ledgeProbe = getZoneInWorld({ hitbox.position + hitbox.size, { 1.f, 1.f } });

	mLedgeAhead = std::none_of(floors.begin(), floors.end(), [&](const SceneNode* floor) {
		return getCollisionTypeWith(*floor) == CollisionType::Block
			&& ledgeProbe.findIntersection(floor->getCollisionBounds()).has_value();
	});
}

float Enemy::getPlayerDistanceX() const
{
	if (!mPlayer)
		return -1.f;

	return std::abs(mPlayer->getPosition().x - getPosition().x);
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

bool Enemy::isPlayerTracked() const
{
	return canSeePlayerFromEverywhere || isPlayerInZone(mEngageZone);
}

void Enemy::updateCurrent(sf::Time dt)
{
	// The jump ends when the enemy is back on the ground. Checked before the update, where the grounded state is from the last collision check.
	// The velocity check skips the takeoff tick, where the enemy is still grounded but already moving up.
	if (mActionState == ActionState::Jumping && isGrounded() && velocity.y >= 0.f)
		mActionState = ActionState::Idle;

	if (isGrounded() && std::abs(getPosition().y - patrolCenter.y) > ENEMY_FLOOR_CHANGE_HEIGHT)
		patrolCenter = getPosition();

	Pawn::updateCurrent(dt);

	if (!mIsBoss && mActionState == ActionState::Dead && isAnimationFinished())
	{
		mBodyTimer -= (dt < mBodyTimer) ? dt : mBodyTimer;
		if (mBodyTimer == sf::Time::Zero)
			mMarkedForRemoval = true;
	}
		
#ifdef _DEBUG

	if (!meleeEnabled && !rangedEnabled)
	{
		setColor(sf::Color::Green);
		DEBUG_LOG_ONCE("Enemy can't attack melee or ranged.");
	}
	
#endif // _DEBUG

}

bool Enemy::shouldEnterShield() const
{
	return shieldEnabled
		&& mShieldReactionTimer == sf::Time::Zero
		&& mPlayer->getActionState() == ActionState::Attacking
		&& isPlayerInZone(mShieldZone)
		&& (mActionState != ActionState::Attacking && !(mActionState == ActionState::Firing && (mFireFrames.empty() || getCurrentFrameIndex() >= mFireFrames.front())));
}

bool Enemy::shouldBypassToShield() const
{
	return shieldEnabled
		&& !hasShieldRaiseAnimation
		&& mShieldReactionTimer == sf::Time::Zero
		&& mActionState == ActionState::Attacking
		&& mPlayer->getActionState() == ActionState::Attacking
		&& getCurrentFrameIndex() < mDamageFrames.front();
}

bool Enemy::shouldLowerShield() const
{
	return mShieldLowerTimer == sf::Time::Zero
		&& !isPlayerInZone(mShieldZone);
}

void Enemy::updateTimers(sf::Time dt)
{
	Pawn::updateTimers(dt);

	// The enemy goes back to its normal color when the hit color timer reaches zero.
	if (mHitColorTimer > sf::Time::Zero)
	{
		mHitColorTimer -= (dt < mHitColorTimer) ? dt : mHitColorTimer;
		if (mHitColorTimer == sf::Time::Zero)
			setColor(sf::Color::White);
	}

	// The shield timers reset whenever the shield is lowered, i.e. the action state left RaisingShield/Shielded in the last tick.
	// At this point mActionState still holds the last tick's final state.
	const bool isShielding = mActionState == ActionState::RaisingShield || mActionState == ActionState::Shielded;
	if (mWasShielding && !isShielding)
	{
		mShieldLowerTimer = shieldLowerTime;
		mShieldReactionTimer = shieldReactionTime;
	}
	mWasShielding = isShielding;

	if (!mPlayer || mPlayer->getActionState() == ActionState::Dead)
		return;

	// The shield reaction timer counts down while the player is in the shield zone, but not while jumping.
	if (shieldEnabled && mShieldReactionTimer > sf::Time::Zero && isPlayerInZone(mShieldZone) && mActionState != ActionState::Jumping)
		mShieldReactionTimer -= (dt < mShieldReactionTimer) ? dt : mShieldReactionTimer;

	// The shield lower timer counts down while the shield is up and the player is out of the shield zone.
	// It resets while the player is in the shield zone.
	if (isPlayerInZone(mShieldZone))
		mShieldLowerTimer = shieldLowerTime;
	else if (mShieldLowerTimer > sf::Time::Zero && isShielding)
		mShieldLowerTimer -= (dt < mShieldLowerTimer) ? dt : mShieldLowerTimer;
}

bool Enemy::isAttackingOrFiring() const
{
	return mActionState == ActionState::Attacking || mActionState == ActionState::Firing;
}

void Enemy::updateBehavior()
{
	// While attacking or firing, only the shield transitions can interrupt.
	if (isAttackingOrFiring())
	{
		if (shouldBypassToShield() || shouldEnterShield())
			mBehaviorState = BehaviorState::Shield;

		return;
	}

	if (!mPlayer || mPlayer->getActionState() == ActionState::Dead)
	{
		mBehaviorState = canSeePlayerFromEverywhere ? BehaviorState::Idle : BehaviorState::Patrol;
		return;
	}

	switch (mBehaviorState)
	{
	case BehaviorState::Idle:
	case BehaviorState::Patrol:
		if (isPlayerInZone(mAttackZone) && meleeEnabled)
			mBehaviorState = BehaviorState::Attack;
		
		else if (shouldEnterShield())
			mBehaviorState = BehaviorState::Shield;

		else if (canSeePlayerFromEverywhere || isPlayerInSight(mDetectionZone))
		{
			if (rangedEnabled && isPlayerInZone(mRangedZone))
				mBehaviorState = BehaviorState::RangedAttack;
			else
				mBehaviorState = BehaviorState::Engage;
		}

		break;
	case BehaviorState::Engage:
		if (!isPlayerTracked())
			mBehaviorState = BehaviorState::Patrol;

		else if (isPlayerInZone(mAttackZone) && meleeEnabled)
			mBehaviorState = BehaviorState::Attack;

		else if (shouldEnterShield())
			mBehaviorState = BehaviorState::Shield;

		else if (isPlayerInSight(mRangedZone) && rangedEnabled)
			mBehaviorState = BehaviorState::RangedAttack;

		break;
	case BehaviorState::Attack:
		if (!isPlayerInZone(mAttackZone))
		{
			if (isPlayerTracked())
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

		else if (shouldEnterShield())
			mBehaviorState = BehaviorState::Shield;

		else if (!isPlayerInZone(mRangedZone))
		{
			if (isPlayerTracked())
				mBehaviorState = BehaviorState::Engage;
			else
				mBehaviorState = BehaviorState::Patrol;
		}

		break;
	case BehaviorState::Shield:
		// Leaves Shield only after the shield is lowered in handleActions.
		if (!isPlayerInZone(mShieldZone) && mActionState != ActionState::RaisingShield && mActionState != ActionState::Shielded)
		{
			if (isPlayerInZone(mRangedZone) && rangedEnabled)
				mBehaviorState = BehaviorState::RangedAttack;
			else if (isPlayerTracked())
				mBehaviorState = BehaviorState::Engage;
			else
				mBehaviorState = BehaviorState::Patrol;
		}
		// Attack has priority: a melee enemy drops the shield as soon as the player stops attacking.
		if (meleeEnabled && mPlayer->getActionState() != ActionState::Attacking)
			mBehaviorState = isPlayerInZone(mAttackZone) ? BehaviorState::Attack : BehaviorState::Engage;

		break;
	}
}

void Enemy::handleActions()
{
	// The enemy does nothing while jumping: no behavior update and no actions until it lands.
	if (mActionState == ActionState::Jumping)
		return;

	// The behavior only updates when actions can be handled, so it doesn't change during hitstun.
	updateBehavior();

	switch (mBehaviorState)
	{
	case BehaviorState::Idle:
		// Stands where it is.
		break;
	case BehaviorState::Patrol:
	{	const float distance = patrolCenter.x - getPosition().x;
		if (mLedgeAhead || (!isInPatrolZone() && getFacingDirection() * distance < 0))
			flipFacing(); }

		executeAction((getFacingDirection() == 1.f) ? ActionID::MoveRight : ActionID::MoveLeft);

		break;
	case BehaviorState::Engage:
		setFacingDirection(mPlayer->getPosition().x - getPosition().x);

		// Waits at the ledge instead of turning around, because it faces the player again every tick.
		if (mLedgeAhead)
			velocity.x = 0.f;
		else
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

		if (canFire())
			executeAction(ActionID::Fire);

		break;
	case BehaviorState::Shield:
	{	const float distance = mPlayer->getPosition().x - getPosition().x;
		if (distance != 0.f)
			setFacingDirection(distance); }

		// Lowers the shield.
		if (shouldLowerShield() && (mActionState == ActionState::RaisingShield || mActionState == ActionState::Shielded))
			mActionState = ActionState::Idle;

		// Raises the shield again if it was interrupted, e.g. by getting hurt while raising it.
		else if (mActionState != ActionState::RaisingShield && mActionState != ActionState::Shielded)
			executeAction(ActionID::RaiseShield);

		break;
	}
}

void Enemy::assertZoneRule() const
{
	assert((mAttackZone.size.x <= mShieldZone.size.x &&
		mShieldZone.size.x <= mDetectionZone.size.x &&
		mDetectionZone.size.x <= mRangedZone.size.x &&
		mRangedZone.size.x < mEngageZone.size.x) &&
		"Enemy behavior zones' relations aren't consistent in horizontal axis with the rule: Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone");

	assert((mAttackZone.size.y <= mShieldZone.size.y &&
		mShieldZone.size.y <= mDetectionZone.size.y &&
		mDetectionZone.size.y <= mRangedZone.size.y &&
		mRangedZone.size.y < mEngageZone.size.y) &&
		"Enemy behavior zones' relations aren't consistent vertical axis with the rule: Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone");
}
