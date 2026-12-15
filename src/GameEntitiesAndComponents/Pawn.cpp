#include "Pawn.h"
#include "Constants.h"

Pawn::Pawn(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox, sf::Time hitstunDuration, float maxHealth, const std::string& name)
	: Entity(texture, frameSize, hitbox, name), hitstunDuration(hitstunDuration), maxHealth(maxHealth), mHealth(maxHealth)
{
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

		actionState = ActionState::Hurt;
		mActionTimer = hitstunDuration;

		// Divide damage by resistance.
		damage /= mResistance;

		// Reduce health by damage, while not letting it go negative.
		mHealth -= (damage < mHealth) ? damage : mHealth;

		// Check if dead.
		if (mHealth <= 0)
			actionState = ActionState::Dead;
	}
}

void Pawn::onHit(Pawn& other)
{
	auto found = std::find(mHitListPerSwing.begin(), mHitListPerSwing.end(), other.getID());
	if (found != mHitListPerSwing.end())
		return;

	other.takeDamage(damage, knockbackVelocity);
	mHitListPerSwing.push_back(other.getID());
}

void Pawn::executeAction(ActionID id)
{
	auto found = mActions.find(id);
	assert(found != mActions.end() && "No action with corresponding ID.");

	// Can be removed in release.
	if (mActionTimer > sf::Time::Zero && actionState == ActionState::Hurt)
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

Pawn::StateExitCondition Pawn::getExitCondition(ActionState state)
{
	switch (state)
	{
	case ActionState::Idle:
		return StateExitCondition::Null;
		break;
	case ActionState::Moving:
		return StateExitCondition::WhenActionStops;
		break;
	case ActionState::Rolling:
		return StateExitCondition::WhenAnimationStops;
		break;
	case ActionState::Jumping:
		return StateExitCondition::Conditional;
		break;
	case ActionState::Falling:
		return StateExitCondition::Conditional;
		break;
	case ActionState::Attacking:
		return StateExitCondition::WhenAnimationStops;
		break;
	case ActionState::Hurt:
		return StateExitCondition::WhenCounterStops;
		break;
	case ActionState::Dead:
		return StateExitCondition::Null;
		break;
	}

	assert(false && "Couldn't return an exit condition.");

	return StateExitCondition::Null;
}

void Pawn::updateCurrent(sf::Time dt)
{
	mExecutedAction = std::nullopt;

	if (mActionTimer <= sf::Time::Zero)
	{
		if (isAlive())
			handleActions();
	}
	else
	{
		mActionTimer -= (dt < mActionTimer) ? dt : mActionTimer;
	}

	Entity::updateCurrent(dt);

	if (isAnimationFinished())
		mHitListPerSwing.clear();
}

void Pawn::addAction(ActionID id, Action action)
{
	auto found = mActions.find(id);
	assert(found == mActions.end() && "ID is already assigned to an action.");

	mActions.insert({ id, action });
}


// TEST ENTITY FUNCTIONS

TestEntity::TestEntity(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox)
	: Pawn(texture, frameSize, hitbox, sf::Time::Zero, 100.f, DEFAULT_STRING.data())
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
			actionState = ActionState::Moving;
		}
	);
	addAction(ActionID::MoveRight, [this]()
		{
			acceleration.x = 4000.f;
			setFacingDirection(1);
			actionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Jump, [this]() {
		velocity.y = -properties.jumpingSpeed;
		actionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Attack, [this]() {
		acceleration.x = 0;
		actionState = ActionState::Attacking;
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

	if (!getExecutedAction() && getExitCondition(actionState) == StateExitCondition::WhenActionStops)
	{
		actionState = ActionState::Idle;
	}
	else if (isAnimationFinished() && getExitCondition(actionState) == StateExitCondition::WhenAnimationStops)
	{
		actionState = ActionState::Idle;
	}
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
	if (isGrounded() && actionState != ActionState::Attacking)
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
	if (actionState == ActionState::Moving)
	{
		playAnimation(TestAnimID::Running);
	}
	else if (actionState == ActionState::Idle)
	{
		playAnimation(TestAnimID::Idle);
	}

	// Non-Looping animations
	if (actionState == ActionState::Attacking)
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