#include "Player.h"
#include "Constants.h"
#include "Input.h"

#include <algorithm>
#include <cmath>

Player::Player(const sf::Texture& texture, const std::string& name)
	: Pawn(texture, PLAYER_FRAME_SIZE, PLAYER_HITBOX, PLAYER_MAX_HEALTH, ProjectileData{}, name)
{
	collisionGroup = CollisionGroup::Player;

	setScale(PLAYER_SCALE);

	knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
	hitstun = PLAYER_HITSTUN_DURATION;
	attackSlideAcceleration = PLAYER_ATTACK_SLIDE_ACCELERATION;

	attackSounds = { SoundID::SwordAttack1, SoundID::SwordAttack2 };
	hitSounds = { SoundID::SwordHit1, SoundID::SwordHit2, SoundID::SwordHit3 };

	properties.maxMovementSpeed = DEFAULT_ENTITY_MAX_MOVEMENT_SPEED;
	properties.jumpingSpeed = DEFAULT_ENTITY_JUMPING_SPEED;

	addAnimationClip(PlayerAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f), true), true);
	addAnimationClip(PlayerAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f), true));
	addAnimationClip(PlayerAnimID::Jump, AnimationClip(2, 6, sf::seconds(0.08f), false));
	addAnimationClip(PlayerAnimID::Fall, AnimationClip(3, 4, sf::seconds(0.1f), true));
	addAnimationClip(PlayerAnimID::SlideStart, AnimationClip(5, 2, sf::seconds(0.06f), false));
	addAnimationClip(PlayerAnimID::Slide, AnimationClip(6, 4, sf::seconds(0.08f), true));
	addAnimationClip(PlayerAnimID::SlideEnd, AnimationClip(7, 3, sf::seconds(0.06f), false));
	addAnimationClip(PlayerAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.065f), false));
	addAnimationClip(PlayerAnimID::Attack2, AnimationClip(9, 8, sf::seconds(0.065f), false));
	addAnimationClip(PlayerAnimID::Attack3, AnimationClip(10, 9, sf::seconds(0.065f), false));
	addAnimationClip(PlayerAnimID::Hurt, AnimationClip(11, 3, sf::seconds(0.08f), false));
	addAnimationClip(PlayerAnimID::Dead, AnimationClip(12, 13, sf::seconds(0.1f), false));

	// Actions
	addAction(ActionID::MoveLeft, [this]()
		{
			if (godMode)
				velocity.x = -PLAYER_GOD_MODE_SPEED;
			else
				acceleration.x = -PLAYER_ACCELERATION;

			setFacingDirection(-1.f);
			if (isGrounded())
				mActionState = ActionState::Moving;
		});

	addAction(ActionID::MoveRight, [this]()
		{
			if (godMode)
				velocity.x = PLAYER_GOD_MODE_SPEED;
			else
				acceleration.x = PLAYER_ACCELERATION;

			setFacingDirection(1.f);
			if (isGrounded())
				mActionState = ActionState::Moving;
		});

	addAction(ActionID::Jump, [this]()
		{
			velocity.y = -properties.jumpingSpeed;
			mActionState = ActionState::Jumping;
		});

	addAction(ActionID::Slide, [this]()
		{
			float dir = getFacingDirection();
			velocity.x = dir * properties.maxMovementSpeed;
			acceleration.x = 0.f;
			invincible = true;
			mSlideTimer = PLAYER_SLIDE_DURATION;
			mSlideEnding = false;
			mActionState = ActionState::Sliding;
		});

	addAction(ActionID::Heal, [this]()
		{
			if (healCount > 0 && getHealth() < maxHealth)
			{
				healCount--;
				heal(PLAYER_HEAL_AMOUNT * mStats.healMultiplier);
				setColor(PLAYER_HEAL_COLOR);
				mHealColorTimer = PLAYER_HEAL_COLOR_DURATION;
			}
		});

	addAction(ActionID::Attack, [this]()
		{
			acceleration.x = 0.f;
			mInComboWindow = false;
			mComboWindowTimer = sf::Time::Zero;
			mActionState = ActionState::Attacking;
			onAttackStart();

			mAttackStep = (mAttackStep % 3) + 1;

			switch(mAttackStep)
			{
			case 1:
				mDamage = PLAYER_ATTACK_1_DAMAGE;
				mDamagebox = PLAYER_ATTACK_1_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_1_DAMAGE_FRAMES;
				knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;

				break;
			case 2:
				mDamage = PLAYER_ATTACK_2_DAMAGE;
				mDamagebox = PLAYER_ATTACK_2_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_2_DAMAGE_FRAMES;
				knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;

				break;
			case 3:
				mDamage = PLAYER_ATTACK_3_DAMAGE;
				mDamagebox = PLAYER_ATTACK_3_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_3_DAMAGE_FRAMES;
				knockbackVelocity = { PLAYER_KNOCKBACK_VELOCITY.x * 1.5f, PLAYER_KNOCKBACK_VELOCITY.y };

				break;
			}

			mDamage += mStats.bonusDamage;
		});
}

Entity::PawnType Player::getType() const
{
	return PawnType::Player;
}

void Player::onCollision(SceneNode& other, CollisionSide side, float push)
{
	Pawn::onCollision(other, side, push);

	if (side == CollisionSide::Top && mActionState == ActionState::Jumping)
	{
		mActionState = ActionState::Falling;
	}
}

void Player::addUpgrade(TempUpgrade::Data upgrade)
{
	SoundPlayer::play(SoundID::Pickup1, 20.f);
	mTempUpgrades.push_back(upgrade);
}

void Player::addUpgrade(PermUpgrade::Data upgrade)
{
	if(mPermUpgrades.size() < permanentUpgradeSlots)
		mPermUpgrades.push_back(upgrade);
	else
	{
		// Currently, this will just remove one upgrade and add the new one.
		// In the future, it would be better to allow player to remove an upgrade
		// themselves before picking the new one. Which at that point, the else
		// case would be removed and any upgrade wouldn't be allowed to be switched
		// without player wanting to.
		mPermUpgrades.pop_back();
		mPermUpgrades.push_back(upgrade);
	}
}

void Player::clearTempUpgrades()
{
	mTempUpgrades.clear();
}

const std::vector<TempUpgrade::Data>& Player::getTempUpgrades() const
{
	return mTempUpgrades;
}

const std::vector<PermUpgrade::Data>& Player::getPermUpgrades() const
{
	return mPermUpgrades;
}

void Player::updateTimers(sf::Time dt)
{
	Pawn::updateTimers(dt);

	// Heal yeþil renk efekti sayacý
	if (mHealColorTimer > sf::Time::Zero)
	{
		if (mHealColorTimer > dt)
			mHealColorTimer -= dt;
		else
		{
			mHealColorTimer = sf::Time::Zero;
			setColor(sf::Color::White);
		}
	}

	// Hurt veya Dead durumuna geçildiyse yarým kalan state bayraklarýný temizle
	if (mActionState != ActionState::Attacking && mInComboWindow)
	{
		mInComboWindow = false;
		mComboWindowTimer = sf::Time::Zero;
		mAttackStep = 0;
	}
	if (mActionState != ActionState::Sliding && (mSlideEnding || mSlideTimer > sf::Time::Zero))
	{
		mSlideEnding = false;
		mSlideTimer = sf::Time::Zero;
	}

	if (mInComboWindow)
	{
		if (mComboWindowTimer > dt)
			mComboWindowTimer -= dt;
		else
		{
			mComboWindowTimer = sf::Time::Zero;
			mInComboWindow = false;
			mAttackStep = 0;
			mActionState = ActionState::Idle;
		}
	}

	if (mActionState == ActionState::Sliding && !mSlideEnding)
	{
		if (mSlideTimer > dt)
			mSlideTimer -= dt;
		else
		{
			mSlideTimer = sf::Time::Zero;
			mSlideEnding = true;
			invincible = false;
		}
	}
}

void Player::updateCurrent(sf::Time dt)
{
	updateUpgrades(dt);

#ifdef _DEBUG

	if (Input::isJustPressed(Input::ID::ToggleGodMode))
		godMode = !godMode;

#endif // _DEBUG

	if (godMode)
	{
		invincible = true;
		damageMultiplier = PLAYER_GOD_MODE_DAMAGE_MULTIPLIER;
		collisionGroup = CollisionGroup::GodMode;
		properties.gravityEnabled = false;
		velocity = sf::Vector2f();
		acceleration = sf::Vector2f();
	}
	else
	{
		if (collisionGroup != CollisionGroup::Player)
		{
			invincible = false;
			damageMultiplier = mStats.damageMultiplier;
			collisionGroup = CollisionGroup::Player;
			properties.gravityEnabled = true;
		}

		if (mActionState == ActionState::Sliding && !mSlideEnding)
		{
			velocity.x = getFacingDirection() * properties.maxMovementSpeed;
		}
		else if (isGrounded() && mActionState != ActionState::Sliding)
		{
			acceleration.x = 0.f;
		}
	}

	if (mActionState == ActionState::Sliding && mSlideEnding &&
		getAnimationClip<PlayerAnimID>() == PlayerAnimID::SlideEnd &&
		isAnimationFinished())
	{
		mSlideEnding = false;
		mActionState = ActionState::Idle;
	}

	Pawn::updateCurrent(dt);
}

void Player::handleActions()
{
	if (godMode)
	{
		if (Input::isPressed(Input::ID::MoveRight))
			executeAction(ActionID::MoveRight);
		if (Input::isPressed(Input::ID::MoveLeft))
			executeAction(ActionID::MoveLeft);
		if (Input::isPressed(Input::ID::MoveUp))
			velocity.y = -PLAYER_GOD_MODE_SPEED;
		if (Input::isPressed(Input::ID::MoveDown))
			velocity.y = PLAYER_GOD_MODE_SPEED;
	}

	if (Input::isJustPressed(Input::ID::Heal))
	{
		executeAction(ActionID::Heal);
	}

	bool canAct = (mActionState != ActionState::Attacking || mInComboWindow) &&
		mActionState != ActionState::Sliding;

	if (canAct && Input::isJustPressed(Input::ID::Attack) && (isGrounded() || godMode))
	{
		executeAction(ActionID::Attack);
	}
	else if (canAct && Input::isPressed(Input::ID::Slide) && isGrounded() && isMoving())
	{
		executeAction(ActionID::Slide);
	}
	else if (canAct && Input::isPressed(Input::ID::Jump) && isGrounded())
	{
		executeAction(ActionID::Jump);
	}
	else if (canAct && Input::isPressed(Input::ID::MoveRight))
	{
		executeAction(ActionID::MoveRight);
	}
	else if (canAct && Input::isPressed(Input::ID::MoveLeft))
	{
		executeAction(ActionID::MoveLeft);
	}
}

void Player::updateUpgrades(sf::Time dt)
{
	bool speedIncreaseRunOff = false;

	for (size_t i = 0; i < mTempUpgrades.size();)
	{
		mTempUpgrades[i].timer += dt;

		if (mTempUpgrades[i].timer >= mTempUpgrades[i].duration)
		{
			if(!speedIncreaseRunOff)
				speedIncreaseRunOff = mTempUpgrades[i].type == TempUpgrade::Type::IncreaseSpeed;
			mTempUpgrades.erase(mTempUpgrades.begin() + i);
		}
		else
			++i;
	}

	mStats = mBaseStats;

	// The permanent ones add and the temporary ones multiply, so the permanent ones go first.
	for (const PermUpgrade::Data& upgrade : mPermUpgrades)
		applyUpgrade(upgrade.type, mStats);
	for (const TempUpgrade::Data& upgrade : mTempUpgrades)
		applyUpgrade(upgrade.type, mStats);

	if (isAlive() && maxHealth != mStats.maxHealth)
	{
		const float gainedHealth = std::max(mStats.maxHealth - maxHealth, 0.f);
		maxHealth = mStats.maxHealth;
		// Also lowers the health to the new maximum if an upgrade was lost.
		setHealth(getHealth() + gainedHealth);
	}

	properties.maxMovementSpeed = mStats.maxMovementSpeed;
	if (speedIncreaseRunOff && std::abs(velocity.x) > properties.maxMovementSpeed && mActionState != ActionState::Hurt)
		velocity.x = std::copysign(properties.maxMovementSpeed, velocity.x);

	damageMultiplier = mStats.damageMultiplier;
	setResistance(mStats.resistance);
}

void Player::applyUpgrade(TempUpgrade::Type type, Stats& stats) const
{
	switch (type)
	{
	case TempUpgrade::Type::IncreaseDamage:
		stats.damageMultiplier *= TEMP_UPGRADE_DAMAGE_MULTIPLIER;
		break;
	case TempUpgrade::Type::IncreaseHeal:
		stats.healMultiplier *= TEMP_UPGRADE_HEAL_MULTIPLIER;
		break;
	case TempUpgrade::Type::IncreaseSpeed:
		stats.maxMovementSpeed *= TEMP_UPGRADE_SPEED_MULTIPLIER;
		break;
	case TempUpgrade::Type::IncreaseResistance:
		stats.resistance *= TEMP_UPGRADE_RESISTANCE_MULTIPLIER;
		break;
	case TempUpgrade::Type::Null:
		break;
	}
}

void Player::applyUpgrade(PermUpgrade::Type type, Stats& stats) const
{
	switch (type)
	{
	case PermUpgrade::Type::HealersWill:
		stats.maxHealth += PERM_UPGRADE_MAX_HEALTH;
		break;
	case PermUpgrade::Type::ShieldOfAtlas:
		stats.resistance += PERM_UPGRADE_RESISTANCE;
		break;
	case PermUpgrade::Type::LaserSword:
		stats.bonusDamage += PERM_UPGRADE_DAMAGE;
		break;
	case PermUpgrade::Type::Null:
		break;
	}
}

void Player::updateAnimations()
{
	switch (mActionState)
	{
	case ActionState::Idle:
		playAnimation(PlayerAnimID::Idle);
		break;

	case ActionState::Moving:
		if (isGrounded())
			playAnimation(PlayerAnimID::Running);
		break;

	case ActionState::Jumping:
		if (getAnimationClip<PlayerAnimID>() != PlayerAnimID::Jump)
		{
			playAnimation(PlayerAnimID::Jump, true);
		}
		else if (isAnimationFinished())
		{
			mActionState = ActionState::Falling;
			playAnimation(PlayerAnimID::Fall);
		}
		break;

	case ActionState::Falling:
		playAnimation(PlayerAnimID::Fall);
		break;

	case ActionState::Sliding:
		if (mSlideEnding)
		{
			playAnimation(PlayerAnimID::SlideEnd);
		}
		else if (getAnimationClip<PlayerAnimID>() == PlayerAnimID::SlideStart && isAnimationFinished())
		{
			playAnimation(PlayerAnimID::Slide, true);
		}
		else if (getAnimationClip<PlayerAnimID>() != PlayerAnimID::Slide)
		{
			playAnimation(PlayerAnimID::SlideStart);
		}
		break;

	case ActionState::Attacking:
	{
		PlayerAnimID targetAnim = PlayerAnimID::Attack1;
		if (mAttackStep == 2)
			targetAnim = PlayerAnimID::Attack2;
		else if (mAttackStep == 3)
			targetAnim = PlayerAnimID::Attack3;

		if (getAnimationClip<PlayerAnimID>() != targetAnim)
		{
			playAnimation(targetAnim, true);
		}
		else if (!mInComboWindow && isAnimationFinished())
		{
			mInComboWindow = true;
			mComboWindowTimer = PLAYER_ATTACK_COMBO_WINDOW;
		}
		break;
	}

	case ActionState::Hurt:
		playAnimation(PlayerAnimID::Hurt, mRestartHurtAnimation);
		break;

	case ActionState::Dead:
		playAnimation(PlayerAnimID::Dead);
		break;

	default:
		break;
	}
}
