#include "Pawn.h"

Pawn::Pawn(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox, sf::Time hitstunDuration, float maxHealth, const std::string& name)
	: Entity(texture, frameSize, hitbox, name), mMaxHealth(maxHealth), mHealth(maxHealth), hitstunDuration(hitstunDuration)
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

void Pawn::takeDamage(float damage, sf::Vector2f knockbackVelocity)
{
	if (!invincible)
	{
		if(knockbackVelocity != sf::Vector2f())
			velocity = knockbackVelocity;

		state = State::Hurt;

		mActionTimer = hitstunDuration;
	
		mHealth -= (damage < mHealth) ? damage : mHealth;

		if (mHealth <= 0)
			state = State::Dead;
	}
}

void Pawn::executeAction(ActionID id)
{
	auto found = mActions.find(id);
	assert(found != mActions.end() && "No action with corresponding ID.");

	// Can be removed in release.
	static bool executeActionMessagePrinted = false;
	if (mActionTimer > sf::Time::Zero && state == State::Hurt && !executeActionMessagePrinted)
	{
		std::cout << "Pawn named " << name << " is hitstun.\nCouldn't execute action.\n";
		executeActionMessagePrinted = true;
		return;
	}
	executeActionMessagePrinted = false;

	mExecutedAction = id;
	found->second();
}

Pawn::StateExitCondition Pawn::getExitCondition(State state)
{
	switch (state)
	{
	case State::Idle:
		return StateExitCondition::Null;
		break;
	case State::Moving:
		return StateExitCondition::WhenActionStops;
		break;
	case State::Rolling:
		return StateExitCondition::WhenAnimationStops;
		break;
	case State::Jumping:
		return StateExitCondition::Conditional;
		break;
	case State::Falling:
		return StateExitCondition::Conditional;
		break;
	case State::Attacking:
		return StateExitCondition::WhenAnimationStops;
		break;
	case State::Hurt:
		return StateExitCondition::WhenCounterStops;
		break;
	case State::Dead:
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
		handleActions();
	}
	else
	{
		mActionTimer -= (dt < mActionTimer) ? dt : mActionTimer;
	}

	Entity::updateCurrent(dt);
}

void Pawn::addAction(ActionID id, Action action)
{
	auto found = mActions.find(id);
	assert(found == mActions.end() && "ID is already assigned to an action.");

	mActions.insert({ id, action });
}


// TEST ENTITY FUNCTIONS

TestEntity::TestEntity(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox)
	: Pawn(texture, frameSize, hitbox)
{
	addAnimationClip(TestAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(TestAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f)));
	addAnimationClip(TestAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.05f), false));

	addAction(ActionID::MoveLeft, [this]()
		{
			acceleration.x = -4000.f;
			setFacingDirection(-1);
			state = State::Moving;
		}
	);
	addAction(ActionID::MoveRight, [this]() 
		{
			acceleration.x = 4000.f;
			setFacingDirection(1);
			state = State::Moving;
		}
	);
	addAction(ActionID::Jump, [this]() {
			velocity.y = -properties.jumpingSpeed;
			state = State::Moving;
		}
	);
	addAction(ActionID::Attack1, [this]() {
			state = State::Attacking;
		}
	);
}

void TestEntity::updateCurrent(sf::Time dt)
{
	if(isGrounded())
		acceleration.x = 0.f;

	Pawn::updateCurrent(dt);

	if (!getExecutedAction() && getExitCondition(state) == StateExitCondition::WhenActionStops)
	{
		state = State::Idle;
	}
	else if (isAnimationFinished() && getExitCondition(state) == StateExitCondition::WhenAnimationStops)
	{
		state = State::Idle;
	}
}

void TestEntity::handleActions()
{
	// Temporary input for the test entity, the player will handle its own input later.

	if (isGrounded())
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
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space) && isGrounded())
	{
		executeAction(ActionID::Jump);
	}
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left))
	{
		executeAction(ActionID::Attack1);
	}
}

void TestEntity::updateAnimations()
{

	// Looping animations
	if (state == State::Moving)
	{
		playAnimation(TestAnimID::Running);
	}
	else if (state == State::Idle)
	{
		playAnimation(TestAnimID::Idle);
	}

	// Non-Looping animations
	if (state == State::Attacking)
	{
		playAnimation(TestAnimID::Attack1);
	}
}