#include "BossRobot.h"
#include "Random.h"

#include <cmath>

BossRobot::BossRobot(
	const sf::Texture& texture,
	const sf::Texture& deathRayStart,
	const sf::Texture& deathRay,
	const Player* player,
	std::pair<float, float> jumpPoints,
	ProjectileData projectileData,
	const std::string& name)
	: Boss(texture, player, ROBOT_FRAME_SIZE, BOSS_ROBOT_HITBOX, BOSS_ROBOT_ZONE_ORIGIN, BOSS_ROBOT_MAX_HEALTH, projectileData, name),
	leftJumpPoint(jumpPoints.first), rightJumpPoint(jumpPoints.second),
	mDeathRayStart(deathRayStart, DEATH_RAY_START_FRAME_SIZE, CollisionGroup::EnemyProjectile, "DeathRayStart"),
	mDeathRay(deathRay, DEATH_RAY_FRAME_SIZE, CollisionGroup::EnemyProjectile, "DeathRay")
{
	addAnimationClip(AnimID::Idle, AnimationClip(0, 2, sf::seconds(0.15f)));
	addAnimationClip(AnimID::Move, AnimationClip(1, 4, sf::seconds(0.1f)), true);
	addAnimationClip(AnimID::Shoot, AnimationClip(4, 13, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(5, 5, hitstun / 5.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(6, 10, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::ShieldRaise, AnimationClip(3, 7, sf::seconds(0.05f), false));
	addAnimationClip(AnimID::ShieldUp, AnimationClip(8, 3, sf::seconds(0.15f)));
	addAnimationClip(AnimID::DeathRay, AnimationClip(7, 16, sf::seconds(0.1f), false));

	mDeathRayStart.animationComp.addClip(RayAnimID::Start, AnimationClip(0, DEATH_RAY_FRAME_COUNT, DEATH_RAY_FRAME_DURATION, false));
	mDeathRay.animationComp.addClip(RayAnimID::Ray, AnimationClip(0, DEATH_RAY_FRAME_COUNT, DEATH_RAY_FRAME_DURATION, false));

	// Positions in the robot's frame pixels, from the sheet notes. The ray tiles start right after the start frame.
	mDeathRayStart.setPosition(BOSS_ROBOT_DEATH_RAY_POSITION);
	mDeathRay.setPosition({ BOSS_ROBOT_DEATH_RAY_POSITION.x + DEATH_RAY_START_FRAME_SIZE.x, BOSS_ROBOT_DEATH_RAY_POSITION.y });

	properties.jumpingSpeed = BOSS_ROBOT_JUMPING_SPEED;
	shieldReactionTime = BOSS_ROBOT_SHIELD_REACTION_TIME;
	mDamage = BOSS_ROBOT_DAMAGE;
	fireCooldown = BOSS_ROBOT_FIRE_COOLDOWN;
	knockbackVelocity = BOSS_ROBOT_KNOCKBACK_VELOCITY;
	projectileComp.data.damage = BOSS_ROBOT_BULLET_DAMAGE;
	attackCooldown = BOSS_ROBOT_ATTACK_COOLDOWN;
	canSeePlayerFromEverywhere = true;
	rangedEnabled = true;
	shieldEnabled = true; 
	playSoundOnFirstDamageFrame = false;
}

void BossRobot::updateCurrent(sf::Time dt)
{
	if (mJumpReactionTimer == sf::Time::Zero && mActionState == ActionState::Shielded && isGrounded() && mPlayer && mPlayer->isAlive())
	{
		// Jumps to the farther jump point.
		const float distToLeft = std::abs(getPosition().x - leftJumpPoint);
		const float distToRight = std::abs(getPosition().x - rightJumpPoint);
		const float target = distToLeft > distToRight ? leftJumpPoint : rightJumpPoint;
		const float dist = std::abs(target - getPosition().x);

		// Air time, up and down. The takeoff speed makes up for the air deceleration over it.
		const float t = 2.f * properties.jumpingSpeed / GRAVITY;
		const float speed = dist / t + 0.5f * properties.airDeceleration * t;

		mJumpVelocityX = std::copysign(speed, target - getPosition().x);

		executeAction(ActionID::Jump);
		mJumpReactionTimer = jumpReactionTime;

		// The jump ends the shield behavior, so the boss makes a fresh decision when it lands instead of raising the shield again.
		mBehaviorState = BehaviorState::Idle;
	}

	Boss::updateCurrent(dt);

	// Getting hurt or dying interrupts the charge.
	if (mCharging && (mActionState == ActionState::Hurt || mActionState == ActionState::Dead))
		endCharge();

	// The boss is invincible while jumping.
	invincible = (mActionState == ActionState::Jumping);

	if (mActionState == ActionState::Jumping)
		mJumpReactionTimer = jumpReactionTime;

	if (mActionState == ActionState::Attacking && getCurrentFrameIndex() == mDeathRayPlayFrame)
	{
		mDeathRayStart.animationComp.play(RayAnimID::Start, true);
		mDeathRay.animationComp.play(RayAnimID::Ray, true);
	}

	// The death ray nodes only animate while the death ray is active.
	if (isDeathRayActive())
	{
		mDeathRayStart.update(dt);
		mDeathRay.update(dt);
	}
}

void BossRobot::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	Boss::drawCurrent(target, states);

	if (invisible || !isDeathRayActive())
		return;

	// The nodes' positions are in the robot's frame pixels, so they are drawn with the sprite's transform.
	states.transform *= getSpriteTransform();
	target.draw(mDeathRayStart, states);

	// The ray is repeated tile by tile, enough times to cover the whole view's width from where it starts.
	const sf::Vector2f tileStep = { static_cast<float>(DEATH_RAY_FRAME_SIZE.x), 0.f };
	const float tileWorldWidth = std::abs(states.transform.transformPoint(tileStep).x - states.transform.transformPoint({}).x);
	const int tileCount = static_cast<int>(std::ceil(100.f * target.getView().getSize().x / tileWorldWidth));

	for (int i = 0; i < tileCount; ++i)
	{
		target.draw(mDeathRay, states);
		states.transform.translate(tileStep);
	}
}

bool BossRobot::isDeathRayActive() const
{
	return mActionState == ActionState::Attacking && getCurrentFrameIndex() >= mDeathRayPlayFrame;
}

void BossRobot::updateBehavior()
{
	Boss::updateBehavior();

	// While the shield is up, the boss stays in Shield, even when the player stops attacking. Only the jump ends it.
	if (mActionState == ActionState::RaisingShield || mActionState == ActionState::Shielded)
		mBehaviorState = BehaviorState::Shield;

	if (mBehaviorState == BehaviorState::Attack && mActionState != ActionState::Attacking && !canAttack())
		mBehaviorState = BehaviorState::RangedAttack;

	// Doesn't cut off a shot, doesn't override the shield, and doesn't attack a dead player.
	if (isAttackingOrFiring() || mBehaviorState == BehaviorState::Shield)
		return;
	if (!mPlayer || mPlayer->getActionState() == ActionState::Dead)
		return;

	if (canAttack())
		mBehaviorState = BehaviorState::Attack;
	else if (shouldCharge())
		startCharge();
	else if (mBehaviorState == BehaviorState::Engage)
	{
		// Faces the player, but doesn't follow it.
		mBehaviorState = BehaviorState::Idle;

		const float distance = mPlayer->getPosition().x - getPosition().x;
		if (distance != 0.f)
			setFacingDirection(distance);
	}
}

void BossRobot::handleActions()
{
	if (!mCharging)
	{
		Boss::handleActions();
		return;
	}

	if ((mChargeTarget - getPosition().x) * mChargeDirection <= 0.f)
	{
		endCharge();
		return;
	}

	setFacingDirection(mChargeDirection);
	executeAction(mChargeDirection > 0.f ? ActionID::MoveRight : ActionID::MoveLeft);
}

bool BossRobot::shouldCharge()
{
	if (mChargeDecisionTimer > sf::Time::Zero || mActionState != ActionState::Idle || !isGrounded() || std::abs(mPlayer->getPosition().y - getPosition().y) > BOSS_ROBOT_CHARGE_MAX_HEIGHT_DIFFERENCE)
		return false;

	// The boss can't charge if it's already at the jump point, or between it and the wall.
	const float playerSide = mPlayer->getPosition().x - getPosition().x;
	if ((getChargeTarget() - getPosition().x) * playerSide <= 0.f)
		return false;

	mChargeDecisionTimer = BOSS_ROBOT_CHARGE_DECISION_COOLDOWN;
	return randomInt(1, 100) <= BOSS_ROBOT_CHARGE_CHANCE;
}

void BossRobot::startCharge()
{
	mCharging = true;
	mChargeTarget = getChargeTarget();
	mChargeDirection = (mChargeTarget > getPosition().x) ? 1.f : -1.f;

	properties.maxMovementSpeed = BOSS_ROBOT_CHARGE_SPEED;
	contactDamage = BOSS_ROBOT_CHARGE_CONTACT_DAMAGE;

	// The charge starts in the next tick, no other action should start in this one.
	mBehaviorState = BehaviorState::Idle;
}

void BossRobot::endCharge()
{
	mCharging = false;
	mChargeDecisionTimer = BOSS_ROBOT_CHARGE_DECISION_COOLDOWN;

	properties.maxMovementSpeed = DEFAULT_ENEMY_MOVEMENT_SPEED;
	contactDamage = DEFAULT_PAWN_CONTACT_DAMAGE;

	// The knockback of the hit that interrupted the charge isn't cut off.
	if (mActionState == ActionState::Moving)
		velocity.x = 0.f;
}

float BossRobot::getChargeTarget() const
{
	return mPlayer->getPosition().x < getPosition().x ? leftJumpPoint : rightJumpPoint;
}

bool BossRobot::shouldLowerShield() const
{
	return false;
}

void BossRobot::updateTimers(sf::Time dt)
{
	Boss::updateTimers(dt);

	// Charge decision timer. Paused while shooting.
	if (mActionState != ActionState::Firing && mChargeDecisionTimer > sf::Time::Zero)
		mChargeDecisionTimer -= (dt < mChargeDecisionTimer) ? dt : mChargeDecisionTimer;

	// The jump reaction timer counts down while the shield is up, and resets otherwise.
	if (mActionState == ActionState::Shielded)
	{
		if (mJumpReactionTimer > sf::Time::Zero)
			mJumpReactionTimer -= (dt < mJumpReactionTimer) ? dt : mJumpReactionTimer;
	}
	else
		mJumpReactionTimer = jumpReactionTime;
}

void BossRobot::onAttackStart()
{
	Boss::onAttackStart();

	mDamagebox = BOSS_ROBOT_DEATH_RAY_DAMAGEBOX;
	mDamageFrames = BOSS_ROBOT_DEATH_RAY_DAMAGE_FRAMES;	

	attackSounds = { SoundID::DeathRay };
	hitSounds = { SoundID::DeathRayHit };
}

void BossRobot::onFireStart()
{
	Boss::onFireStart();

	mFireFrames = BOSS_ROBOT_SHOOT_FIRE_FRAMES;
	mFireOffset = ROBOT_SHOOT_2_FIRE_OFFSET;
}

void BossRobot::updateAnimations()
{
	switch (mActionState)
	{
	case ActionState::Idle:
	case ActionState::Jumping:
		playAnimation(AnimID::Idle);

		break;
	case ActionState::Moving:
		playAnimation(AnimID::Move);

		break;
	case ActionState::Attacking:
		playAnimation(AnimID::DeathRay);

		break;
	case ActionState::Hurt:
		playAnimation(AnimID::Hurt, mRestartHurtAnimation);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	case ActionState::RaisingShield:
		playAnimation(AnimID::ShieldRaise);

		break;
	case ActionState::Shielded:
		playAnimation(AnimID::ShieldUp);

		break;
	case ActionState::Firing:
		playAnimation(AnimID::Shoot);

		break;
	}
}
