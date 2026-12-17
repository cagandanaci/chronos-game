#include "Pawn.h"
#include "Constants.h"
#include "Debug.h"
#include "Random.h"

#include <algorithm>
#include <cassert>

Pawn::Pawn(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox, float maxHealth, ProjectileData projectileData, const std::string& name)
	: Entity(texture, frameSize, hitbox, name),
	projectileComp(*this, projectileData),
	maxHealth(maxHealth),
	mHealth(maxHealth)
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

void Pawn::resetAttackCooldown()
{
	mCooldownTimer = attackCooldown;
}

void Pawn::onAttackStart()
{
	mCurrentAttackVariant = randomInt(0, attackVariation - 1);
}

int Pawn::getAttackVariant() const
{
	return mCurrentAttackVariant;
}

void Pawn::onFireStart()
{
	mCurrentFireVariant = randomInt(0, fireVariation - 1);
}

int Pawn::getFireVariant() const
{
	return mCurrentFireVariant;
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

		// Check if pawn is dead.
		if (mHealth <= 0)
			mActionState = ActionState::Dead;
	}
}

void Pawn::onHit(Pawn& other, bool isDamageboxHit)
{
	if (isDamageboxHit)
	{
		auto foundInDamageFrames = std::find(mDamageFrames.begin(), mDamageFrames.end(), getCurrentFrameIndex());
		if (foundInDamageFrames == mDamageFrames.end())
			return;

		auto foundInHitList = std::find(mHitListPerSwing.begin(), mHitListPerSwing.end(), other.getID());
		if (foundInHitList != mHitListPerSwing.end())
			return;
	}
	else
	{
		if (mCooldownTimer != sf::Time::Zero)
			return;

		mCooldownTimer = mContactCooldown;
	}

	// knockbackVelocity is set for a right-facing pawn, so its x is flipped when facing left.
	other.takeDamage(damage, { knockbackVelocity.x * getFacingDirection(), knockbackVelocity.y });
	mHitListPerSwing.push_back(other.getID());
}

void Pawn::executeAction(ActionID id)
{
	auto found = mActions.find(id);
	assert(found != mActions.end() && "No action with corresponding ID.");

#ifdef _DEBUG

	if (mActionTimer > sf::Time::Zero && mActionState == ActionState::Hurt)
	{
		setColor(sf::Color::Green);
		DEBUG_LOG_ONCE("Pawn named " << name << " is hitstun.\nCouldn't execute action.\n");
	}

#endif // _DEBUG

	mExecutedAction = id;
	found->second();
}

void Pawn::updateCurrent(sf::Time dt)
{
	mExecutedAction = std::nullopt;

	// Action handling is disabled if the timer isn't zero.
	if (mActionTimer <= sf::Time::Zero)
	{
		if (isAlive())
			handleActions();
	}
	else
		mActionTimer -= (dt < mActionTimer) ? dt : mActionTimer;
	
	// Horizontal acceleration is set to zero in air when there is no move input
	if (!isGrounded() && mExecutedAction != ActionID::MoveLeft && mExecutedAction != ActionID::MoveRight)
			acceleration.x = 0.f;

	// Updating cooldown timer.
	if (mCooldownTimer > sf::Time::Zero)
		mCooldownTimer -= (dt < mCooldownTimer) ? dt : mCooldownTimer;

	Entity::updateCurrent(dt);

	if (mActionState == ActionState::Firing && getCurrentFrameIndex() == mFireFrame && !mFiredInThisClip)
	{
		projectileComp.fire(mFireOffset);
		mFiredInThisClip = true;
	}

	projectileComp.update(dt);

	updateActionState();

	// If an animation is finished:
	if (isAnimationFinished())
	{
		mFireFrame = -1;
		mHitListPerSwing.clear();
		mFiredInThisClip = false;
	}
}

void Pawn::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (drawDamagebox)
	{
		sf::RectangleShape damageboxShape(mDamagebox.size);
		damageboxShape.setPosition(mDamagebox.position);
		damageboxShape.setFillColor(sf::Color(255, 0, 0, 120));

		// The damagebox is in the sprite's local space.
		sf::RenderStates boxStates = states;
		boxStates.transform *= getSpriteTransform();
		target.draw(damageboxShape, boxStates);
	}

	Entity::drawCurrent(target, states);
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
		if (!mExecutedAction.has_value())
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
	case ActionState::Firing:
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

TestEntity::TestEntity(const sf::Texture& texture)
	: Pawn(texture, PLAYER_FRAME_SIZE, PLAYER_HITBOX, PLAYER_MAX_HEALTH, {}, DEFAULT_STRING.data())
{
	collisionGroup = CollisionGroup::Player;
	hitstunDuration = sf::seconds(0.3f);

	knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;

	addAnimationClip(TestAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(TestAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f)));
	addAnimationClip(TestAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack2, AnimationClip(9, 8, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack3, AnimationClip(10, 9, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Hurt, AnimationClip(11, 3, hitstunDuration / 3.f, false));
	addAnimationClip(TestAnimID::Dead, AnimationClip(12, 13, sf::seconds(0.1f), false));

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
			velocity.y = -properties.jumpingSpeed;
			mActionState = ActionState::Moving;
		}
	);
	addAction(ActionID::Attack, [this]() {
			acceleration.x = 0;
			mActionState = ActionState::Attacking;
		}
	);
}

Entity::PawnType TestEntity::getType() const
{
	return PawnType::Player;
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
		if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A) && sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
		{
			mActionState = ActionState::Idle;
			velocity.x = 0.f;
			acceleration.x = 0.f;
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A))
		{
			executeAction(ActionID::MoveLeft);
		}
		else if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D))
		{
			executeAction(ActionID::MoveRight);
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
			mDamagebox = { { 41.f, 8.f },{ 46.f, 56.f } };
			mDamageFrames = { 3, 4 };
		}

		if (getAnimationClip<TestAnimID>() == TestAnimID::Attack2 && isAnimationFinished())
		{
			playAnimation(TestAnimID::Attack3, true);
			mDamagebox = { { 25.f, 7.f },{ 72.f, 49.f } };
			mDamageFrames = { 3, 4, 5 };
		}
	}

	if (mActionState == ActionState::Hurt)
		playAnimation(TestAnimID::Hurt);

	if (mActionState == ActionState::Dead)
		playAnimation(TestAnimID::Dead);
}