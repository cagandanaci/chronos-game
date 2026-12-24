#include "Player.h"
#include "Constants.h"

namespace
{
	const sf::Time PLAYER_ATTACK_COMBO_WINDOW = sf::seconds(1.f);
	const sf::Time PLAYER_SLIDE_DURATION = sf::seconds(0.25f);
}

// TODO(Moustafa):
// 
// 1. I fixed the bug with isMoving(), and Pawn no longer stops slide which ended up making the 
// player be able to slide as inteded. If you end up noticing other bugs with Entity or Pawn code, 
// notify me.
// 
// 2. Properties should not be modified at by actions, so the line:
//		properties.groundDeceleration = 0.f;
// and
//		properties.groundDeceleration = DEFAULT_ENTITY_GROUND_DECELERATION;
// in the Slide action should be removed. Instead you can set the velocity.x to the slide speed
// in every game tick.
// 
// One bug I assume caused by this is when player gets hit by an enemy while its Slide End animation 
// is still playing, players deceleration isn't set to its original value.
//
// 3. Constants should be used for damages and other values as well. For consistency, every constant
// used should be in Constants.h, including attack combo window and slide duration. All constants 
// should be constexpr.
// 
// 4. Attack variation is for randomizing, it was used for enemies. You already use a custom 
// attack step instead.
// 
// 5. Let attack 3 only have a knockback twice as much as the other ones.
// 
// 6. When an attack animation is finished, the player should stay in the last frame until
// the combo timer runs out, then the attack combo should start from the first attack
// when the player presses LMB again.
//
// 7. Currently wall sliding is not planned to be used, you can remove its animation.
//
// 8. Add a god mode for the player, switched in code, implementation is up to you. This god mode will be used for 
// debugging during level testing only, so ignore what happens with its animations. God mode will enable
// invincible, change the movement actions to set velocity instead of acceleration, disable gravity and allow
// movement upwards and downwards with W-S keys, and set the collision group to the DefaultNode, which 
// will return NoCollision with its all getCollisionTypeWith calls for it. 
// 
// Disabling god mode will set everything to default.
//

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
			}
			else if (mAttackStep == 2)
			{
				mDamage = 15.f;
				mDamagebox = PLAYER_ATTACK_2_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_2_DAMAGE_FRAMES;
			}
			else
			{
				mDamage = 25.f;
				mDamagebox = PLAYER_ATTACK_3_DAMAGEBOX;
				mDamageFrames = PLAYER_ATTACK_3_DAMAGE_FRAMES;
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
		}
	}
}

void Player::updateCurrent(sf::Time dt)
{
	if (isGrounded() && mActionState != ActionState::Sliding)
		acceleration.x = 0.f;

	if (mActionState == ActionState::Sliding && mSlideEnding &&
		getAnimationClip<PlayerAnimID>() == PlayerAnimID::SlideEnd &&
		isAnimationFinished())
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
