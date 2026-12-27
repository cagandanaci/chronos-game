#include "Player.h"
#include "Constants.h"
#include "Input.h"

// TODO(Moustafa): 
// 
// NEW: Use the new Input namespace in Input.h for actions. Read the namespace before proceeding.
// The namespace also has the isJustPressed function that you should use instead of doing the logic yourself.
//
// 1. Change heal to its own action, create an action ID for it called "Heal".
// 
// 2. Set character's color green (check Entity::setColor) when it heals, the color
// overlay should not happen if heal fails (no heal left). It should last a short 
// time, try 0.1 seconds, experiment with timing and color (sf::Color(r, g, b) 
// constructor can help trying different colors. It uses RGB color coding.)
// 
// 3. Double the god mode speed.
// 
// 4. Make mGodMode public and rename it to godMode, remove its setter and 
// getter and instead set the god mode values in updateCurrent.
//
// 5. Make the knockback factor 1.5, and make the factor for x only.

Player::Player(const sf::Texture& texture, const std::string& name)
	: Pawn(texture, PLAYER_FRAME_SIZE, PLAYER_HITBOX, PLAYER_MAX_HEALTH, ProjectileData{}, name)
{
	collisionGroup = CollisionGroup::Player;

	setScale(PLAYER_SCALE);

	knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
	hitstun = PLAYER_HITSTUN_DURATION;
	attackSlideAcceleration = PLAYER_ATTACK_SLIDE_ACCELERATION;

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
			if (mGodMode)
				velocity.x = -PLAYER_GOD_MODE_SPEED;
			else
				acceleration.x = -PLAYER_ACCELERATION;

			setFacingDirection(-1.f);
			if (isGrounded())
				mActionState = ActionState::Moving;
		});

	addAction(ActionID::MoveRight, [this]()
		{
			if (mGodMode)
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

	addAction(ActionID::Attack, [this]()
		{
			acceleration.x = 0.f;
			mInComboWindow = false;
			mComboWindowTimer = sf::Time::Zero;
			mActionState = ActionState::Attacking;
			onAttackStart();

			mAttackStep = (mAttackStep % 3) + 1;

			if (mAttackStep == 1)
			{
				mDamage = PLAYER_ATTACK_1_DAMAGE;
				mDamagebox = PLAYER_ATTACK_1_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_1_DAMAGE_FRAMES;
				knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
			}
			else if (mAttackStep == 2)
			{
				mDamage = PLAYER_ATTACK_2_DAMAGE;
				mDamagebox = PLAYER_ATTACK_2_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_2_DAMAGE_FRAMES;
				knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
			}
			else
			{
				mDamage = PLAYER_ATTACK_3_DAMAGE;
				mDamagebox = PLAYER_ATTACK_3_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_3_DAMAGE_FRAMES;
				knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY * 2.f;
			}
		});
}

Entity::PawnType Player::getType() const
{
	return PawnType::Player;
}

void Player::setGodMode(bool enabled)
{
	mGodMode = enabled;
	if (mGodMode)
	{
		invincible = true;
		collisionGroup = CollisionGroup::DefaultNode;
		properties.gravityEnabled = false;
		velocity = { 0.f, 0.f };
		acceleration = { 0.f, 0.f };
	}
	else
	{
		invincible = false;
		collisionGroup = CollisionGroup::Player;
		properties.gravityEnabled = true;
		velocity = { 0.f, 0.f };
		acceleration = { 0.f, 0.f };
	}
}

bool Player::isGodMode() const
{
	return mGodMode;
}

void Player::updateTimers(sf::Time dt)
{
	Pawn::updateTimers(dt);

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
	if (mGodMode)
	{
		/* delete this comment after reading it.
		velocity.x = 0.f;
		velocity.y = 0.f;
		You can instead set velocity to zero like this: */
		velocity = sf::Vector2f();
	}
	else if (mActionState == ActionState::Sliding && !mSlideEnding)
	{
		velocity.x = getFacingDirection() * properties.maxMovementSpeed;
	}
	else if (isGrounded() && mActionState != ActionState::Sliding)
	{
		acceleration.x = 0.f;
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
	if (mGodMode)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
			executeAction(ActionID::MoveRight);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
			executeAction(ActionID::MoveLeft);
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W))
			velocity.y = -PLAYER_GOD_MODE_SPEED;
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S))
			velocity.y = PLAYER_GOD_MODE_SPEED;
		return;
	}

	/*
		Move the Heal to its own action, add an ActionID for it called "Heal".
	*/

	// Heal (C key)
	bool healPressedNow = sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::C);
	bool healJustPressed = healPressedNow && !mHealPressedLastFrame;
	mHealPressedLastFrame = healPressedNow;

	if (healJustPressed && healCount > 0 && getHealth() < maxHealth)
	{
		healCount--;
		heal(PLAYER_HEAL_AMOUNT);
	}

	bool attackPressedNow = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	bool attackJustPressed = attackPressedNow && !mAttackPressedLastFrame;
	mAttackPressedLastFrame = attackPressedNow;

	bool canAct = (mActionState != ActionState::Attacking || mInComboWindow) &&
		mActionState != ActionState::Sliding;

	bool ctrlPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::LControl) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::RControl);

	if (canAct && attackJustPressed && isGrounded())
	{
		executeAction(ActionID::Attack);
	}
	else if (canAct && ctrlPressed && isGrounded() && isMoving())
	{
		executeAction(ActionID::Slide);
	}
	else if (canAct && sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space) && isGrounded())
	{
		executeAction(ActionID::Jump);
	}
	else if (canAct && sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
	{
		executeAction(ActionID::MoveRight);
	}
	else if (canAct && sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
	{
		executeAction(ActionID::MoveLeft);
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
