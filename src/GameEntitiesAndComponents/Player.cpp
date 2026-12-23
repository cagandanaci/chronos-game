#include "Player.h"
#include "Constants.h"

namespace
{
	const sf::Time PLAYER_ATTACK_COMBO_WINDOW = sf::seconds(1.f);
	const sf::Time PLAYER_SLIDE_DURATION = sf::seconds(0.45f);
}

Player::Player(const sf::Texture& texture, const std::string& name)
	: Pawn(texture, PLAYER_FRAME_SIZE, PLAYER_HITBOX, PLAYER_MAX_HEALTH, ProjectileData{}, name)
{
	collisionGroup = CollisionGroup::Player;

	setScale(PLAYER_SCALE);

	knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
	hitstun = PLAYER_HITSTUN_DURATION;
	attackVariation = 3;
	attackSlideAcceleration = PLAYER_ATTACK_SLIDE_ACCELERATION;

	properties.maxMovementSpeed = DEFAULT_ENTITY_MAX_MOVEMENT_SPEED;
	properties.jumpingSpeed = DEFAULT_ENTITY_JUMPING_SPEED;

	// Animations matching sheet-notes.txt (row, frameCount, frameDuration, loop)
	addAnimationClip(PlayerAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f), true), true);
	addAnimationClip(PlayerAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f), true));
	addAnimationClip(PlayerAnimID::Jump, AnimationClip(2, 6, sf::seconds(0.08f), false));
	addAnimationClip(PlayerAnimID::Fall, AnimationClip(3, 4, sf::seconds(0.1f), true));
	addAnimationClip(PlayerAnimID::WallSliding, AnimationClip(4, 4, sf::seconds(0.1f), true));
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
			acceleration.x = -PLAYER_ACCELERATION;
			setFacingDirection(-1.f);
			if (isGrounded())
				mActionState = ActionState::Moving;
		});

	addAction(ActionID::MoveRight, [this]()
		{
			acceleration.x = PLAYER_ACCELERATION;
			setFacingDirection(1.f);
			if (isGrounded())
				mActionState = ActionState::Moving;
		});

	addAction(ActionID::Jump, [this]()
		{
			velocity.y = -properties.jumpingSpeed;
			mActionState = ActionState::Jumping;
			playAnimation(PlayerAnimID::Jump, true);
		});

	addAction(ActionID::Slide, [this]()
		{
			float dir = getFacingDirection();
			velocity.x = dir * properties.maxMovementSpeed;
			acceleration.x = 0.f;
			properties.groundDeceleration = 0.f;
			invincible = true;
			mSlideTimer = PLAYER_SLIDE_DURATION;
			mSlideEnding = false;
			mActionState = ActionState::Sliding;
			playAnimation(PlayerAnimID::SlideStart, true);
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
				mDamage = 10.f;
				mDamagebox = PLAYER_ATTACK_1_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_1_DAMAGE_FRAMES;
				playAnimation(PlayerAnimID::Attack1, true);
			}
			else if (mAttackStep == 2)
			{
				mDamage = 15.f;
				mDamagebox = PLAYER_ATTACK_2_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_2_DAMAGE_FRAMES;
				playAnimation(PlayerAnimID::Attack2, true);
			}
			else
			{
				mDamage = 20.f;
				mDamagebox = PLAYER_ATTACK_3_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_3_DAMAGE_FRAMES;
				playAnimation(PlayerAnimID::Attack3, true);
			}
		});
}

	Entity::PawnType Player::getType() const

{
	return PawnType::Player;
}

void Player::updateTimers(sf::Time dt)
{
	Pawn::updateTimers(dt);

	if (mInComboWindow)
	{
		if (mComboWindowTimer > dt)
			mComboWindowTimer -= dt;
		else
		{
			mComboWindowTimer = sf::Time::Zero;
			mInComboWindow = false;
			mAttackStep = 0;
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
			playAnimation(PlayerAnimID::SlideEnd, true);
		}
	}
}

void Player::updateCurrent(sf::Time dt)
{
	if (isGrounded() && mActionState != ActionState::Sliding)
		acceleration.x = 0.f;

	if (mActionState == ActionState::Sliding && mSlideEnding && isAnimationFinished())
	{
		mSlideEnding = false;
		properties.groundDeceleration = DEFAULT_ENTITY_GROUND_DECELERATION;
		mActionState = ActionState::Idle;
	}

	Pawn::updateCurrent(dt);
}

void Player::handleActions()
{
	bool attackPressedNow = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	bool attackJustPressed = attackPressedNow && !mAttackPressedLastFrame;
	mAttackPressedLastFrame = attackPressedNow;

	// Lock all actions during active attack (until combo window opens) or slide
	if ((mActionState == ActionState::Attacking && !mInComboWindow) ||
		mActionState == ActionState::Sliding)
	{
		return;
	}

	// LMB: Attack on press (grounded)
	if (attackJustPressed && isGrounded())
	{
		executeAction(ActionID::Attack);
		return;
	}

	// Ctrl: Slide if grounded and moving
	bool ctrlPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::LControl) ||
		sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::RControl);
	if (ctrlPressed && isGrounded() && isMoving())
	{
		executeAction(ActionID::Slide);
		return;
	}

	// Space: Jump if grounded
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space) && isGrounded())
	{
		executeAction(ActionID::Jump);
		return;
	}

	// A-D: Horizontal movement
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
	{
		executeAction(ActionID::MoveRight);
	}
	else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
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
		if (isAnimationFinished())
			playAnimation(PlayerAnimID::Fall);
		break;

	case ActionState::Falling:
		playAnimation(PlayerAnimID::Fall);
		break;

	case ActionState::Sliding:
		if (!mSlideEnding && getAnimationClip<PlayerAnimID>() == PlayerAnimID::SlideStart && isAnimationFinished())
			playAnimation(PlayerAnimID::Slide, true);
		break;

	case ActionState::Attacking:
		if (!mInComboWindow && isAnimationFinished())
		{
			mInComboWindow = true;
			mComboWindowTimer = PLAYER_ATTACK_COMBO_WINDOW;
		}
		break;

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
