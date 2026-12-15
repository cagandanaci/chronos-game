#include "Pawn.h"
#include "Constants.h"

Pawn::Pawn(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox, float maxHealth, const std::string& name)
	: Entity(texture, frameSize, hitbox, name), maxHealth(maxHealth), mHealth(maxHealth)
{
}

Pawn::ActionState Pawn::getActionState() const
{
	return mActionState;
}

std::optional<Pawn::ActionID> Pawn::getExecutedAction() const
{
	return mExecutedAction;
}

float Pawn::getHealth() const
{
	return mHealth;
}

bool Pawn::isAlive() const
{
	return mHealth > 0;
}

void Pawn::setHealth(float health)
{
	mHealth = health < maxHealth ? health : maxHealth;
	mHealth = mHealth > 0 ? mHealth : 0;
}

void Pawn::heal(float healAmount)
{
	setHealth(mHealth + healAmount);
}

bool Pawn::canAttack() const
{
	return mCooldownTimer == sf::Time::Zero;
}

void Pawn::resetCooldown()
{
	mCooldownTimer = attackCooldown;
}

sf::FloatRect Pawn::getDamagebox() const
{
	sf::Transform transform = getWorldTransform();
	transform *= getSpriteTransform();
	return transform.transformRect(mDamagebox);
}

const std::vector<int>& Pawn::getDamageFrames() const
{
	return mDamageFrames;
}

float Pawn::getResistance() const
{
	return mResistance;
}

void Pawn::setResistance(float resistance)
{
	assert(resistance && "Resistance can't be zero.");
	mResistance = resistance;
}

void Pawn::takeDamage(float damage, sf::Vector2f knockbackVelocity)
{
	assert(damage > 0 && "Damage must be positive");

	if (!invincible)
	{
		if (knockbackVelocity != sf::Vector2f())
			velocity = knockbackVelocity;

		mActionState = ActionState::Hurt;
		mActionTimer = hitstunDuration;

		// Divide damage by resistance.
		damage /= mResistance;

		// Reduce health by damage, while not letting it go negative.
		mHealth -= (damage < mHealth) ? damage : mHealth;

		// Check if dead.
		if (mHealth <= 0)
			mActionState = ActionState::Dead;
	}
}

void Pawn::onHit(Pawn& other)
{
	auto foundInDamageFrames = std::find(mDamageFrames.begin(), mDamageFrames.end(), getCurrentFrameIndex());
	if (foundInDamageFrames == mDamageFrames.end())
		return;

	auto foundInHitList = std::find(mHitListPerSwing.begin(), mHitListPerSwing.end(), other.getID());
	if (foundInHitList != mHitListPerSwing.end())
		return;

	other.takeDamage(damage, knockbackVelocity);
	mHitListPerSwing.push_back(other.getID());
}

void Pawn::executeAction(ActionID id)
{
	auto found = mActions.find(id);
	assert(found != mActions.end() && "No action with corresponding ID.");

	// Can be removed in release.
	if (mActionTimer > sf::Time::Zero && mActionState == ActionState::Hurt)
	{
		if (!mExecuteActionMessagePrinted)
		{
			std::cout << "Pawn named " << name << " is hitstun.\nCouldn't execute action.\n";
			mExecuteActionMessagePrinted = true;
		}
		return;
	}
	mExecuteActionMessagePrinted = false;

	mExecutedAction = id;
	found->second();
}

void Pawn::updateCurrent(sf::Time dt)
{
	mExecutedAction = std::nullopt;
<<<<<<< HEAD
	
	// Action handling is disabled if the timer isn't zero.
	if (mActionTimer <= sf::Time::Zero)
		handleActions();
=======

	if (mActionTimer <= sf::Time::Zero)
	{
		if (isAlive())
			handleActions();
	}
>>>>>>> a71488284b9a41def421777989223b1d324335f8
	else
		mActionTimer -= (dt < mActionTimer) ? dt : mActionTimer;
	
	// Horizantal acceleration is set to zero in air when there is no move input
	if (!isGrounded() && mExecutedAction != ActionID::MoveLeft && mExecutedAction != ActionID::MoveRight)
			acceleration.x = 0.f;

	// Updating cooldown timer.
	if (mCooldownTimer > sf::Time::Zero)
		mCooldownTimer -= (dt < mCooldownTimer) ? dt : mCooldownTimer;

	Entity::updateCurrent(dt);

	updateActionState();

	// If an animation is finished, clear the hit list.
	if (isAnimationFinished())
		mHitListPerSwing.clear();
}

void Pawn::addAction(ActionID id, Action action)
{
	auto found = mActions.find(id);
	assert(found == mActions.end() && "ID is already assigned to an action.");

	mActions.insert({ id, action });
}

void Pawn::updateActionState()
{
	switch (mActionState)
	{
	case ActionState::Moving:
		if (mExecutedAction == std::nullopt)
			mActionState = ActionState::Idle;

		break;
	case ActionState::Sliding:
		if (mActionTimer == sf::Time::Zero)
			mActionState = ActionState::Idle;

		break;
	case ActionState::Jumping:
		if (isAnimationFinished())
			mActionState = ActionState::Falling;

		break;
	case ActionState::Falling:
		if (isGrounded())
			mActionState = ActionState::Idle;

		break;
	case ActionState::Attacking:
		if (isAnimationFinished())
			mActionState = ActionState::Idle;

		break;
	case ActionState::Hurt:
		if (mActionTimer == sf::Time::Zero)
			mActionState = ActionState::Idle;

		break;
	}
}


// TEST ENTITY FUNCTIONS

TestEntity::TestEntity(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox)
<<<<<<< HEAD
	: Pawn(texture, frameSize, hitbox, 0, DEFAULT_STRING.data())
=======
	: Pawn(texture, frameSize, hitbox, sf::Time::Zero, 100.f, DEFAULT_STRING.data())
>>>>>>> a71488284b9a41def421777989223b1d324335f8
{
	collisionGroup = CollisionGroup::Player;

	addAnimationClip(TestAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(TestAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f)));
	addAnimationClip(TestAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack2, AnimationClip(9, 8, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack3, AnimationClip(10, 9, sf::seconds(0.065f), false));

	addAction(ActionID::MoveLeft, [this]()
		{
			acceleration.x = -4000.f;
			setFacingDirection(-1);
			mActionState = ActionState::Moving;
		}
	);
	addAction(ActionID::MoveRight, [this]()
		{
			acceleration.x = 4000.f;
			setFacingDirection(1);
			mActionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Jump, [this]() {
<<<<<<< HEAD
			velocity.y = -properties.jumpingSpeed;
			mActionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Attack, [this]() {
			acceleration.x = 0;
			mActionState = ActionState::Attacking;
=======
		velocity.y = -properties.jumpingSpeed;
		actionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Attack, [this]() {
		acceleration.x = 0;
		actionState = ActionState::Attacking;
>>>>>>> a71488284b9a41def421777989223b1d324335f8
		}
	);
}

Pawn::Type TestEntity::getType() const
{
	return Type::Player;
}

void TestEntity::updateCurrent(sf::Time dt)
{
	if (isGrounded())
		acceleration.x = 0.f;

	Pawn::updateCurrent(dt);
}

void TestEntity::handleActions()
{
	// Temporary input for the test entity, the player will handle its own input later.

	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space) && isGrounded())
	{
		executeAction(ActionID::Jump);
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		executeAction(ActionID::Attack);
	}
	if (mActionState != ActionState::Attacking)
	{
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
		{
			executeAction(ActionID::MoveRight);
		}
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
		{
			executeAction(ActionID::MoveLeft);
		}
	}
}

void TestEntity::updateAnimations()
{
	// Looping animations
	if (mActionState == ActionState::Moving)
	{
		playAnimation(TestAnimID::Running);
	}
	else if (mActionState == ActionState::Idle)
	{
		playAnimation(TestAnimID::Idle);
	}

	// Non-Looping animations
	if (mActionState == ActionState::Attacking)
	{
		if ((getAnimationClip<TestAnimID>() == TestAnimID::Attack3 && isAnimationFinished()) || isAnimationLooping())
		{
			playAnimation(TestAnimID::Attack1, true);
			mDamagebox = { { 53.f, 33.f },{ 48.f, 20.f } };
			mDamageFrames = { 3, 4, 5 };
		}

		if (getAnimationClip<TestAnimID>() == TestAnimID::Attack1 && isAnimationFinished())
		{
			playAnimation(TestAnimID::Attack2, true);
			mDamagebox = { { 41.f, 16.f },{ 46.f, 48.f } };
			mDamageFrames = { 3, 4 };
		}

		if (getAnimationClip<TestAnimID>() == TestAnimID::Attack2 && isAnimationFinished())
		{
			playAnimation(TestAnimID::Attack3, true);
			mDamagebox = { { 25.f, 7.f },{ 62.f, 49.f } };
			mDamageFrames = { 3, 4, 5 };
		}
	}
}