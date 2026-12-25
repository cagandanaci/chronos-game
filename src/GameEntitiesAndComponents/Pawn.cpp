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
	// The origin of pawns is at their feet, the bottom center of the hitbox.
	setSpriteOrigin({ hitbox.position.x + hitbox.size.x / 2.f, hitbox.position.y + hitbox.size.y });
}

bool Pawn::wasPushedIntoWall() const
{
	return mPushedIntoWall;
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
	return mCooldownTimer == sf::Time::Zero && mActionState != ActionState::Attacking;
}

bool Pawn::canFire() const
{
	return projectileComp.canFire() && mFireCooldownTimer == sf::Time::Zero && mActionState != ActionState::Firing;
}

void Pawn::resetAttackCooldown()
{
	mCooldownTimer = attackCooldown;
}

void Pawn::onAttackStart()
{
	mCurrentAttackVariant = chooseAttackVariant();
}

int Pawn::chooseAttackVariant() const
{
	return randomInt(1, attackVariation);
}

int Pawn::getAttackVariant() const
{
	return mCurrentAttackVariant;
}

void Pawn::onFireStart()
{
	mCurrentFireVariant = randomInt(1, fireVariation);
	mVolleyID = sNextVolleyID++;
}

int Pawn::getFireVariant() const
{
	return mCurrentFireVariant;
}

unsigned int Pawn::getVolleyID() const
{
	return mVolleyID;
}

unsigned int Pawn::getHurtVolley() const
{
	return mHurtVolley;
}

void Pawn::setHurtVolley(unsigned int volleyID)
{
	mHurtVolley = volleyID;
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

float Pawn::getDamage() const
{
	return mDamage;
}

bool Pawn::isInFront(const SceneNode& causer) const
{
	return (causer.getWorldPosition().x - getWorldPosition().x) * getFacingDirection() >= 0.f;
}

void Pawn::takeDamage(float damage, SceneNode& causer, sf::Vector2f knockbackVelocity)
{
	assert(damage >= 0 && "Damage can't be negative");

	if (invincible)
		return;

	// Blocked hit: no damage, shorter hitstun and weaker horizontal knockback. The pawn stays Shielded.
	if (mActionState == ActionState::Shielded && isInFront(causer))
	{
		if (knockbackVelocity != sf::Vector2f())
			velocity = knockbackVelocity * BLOCKED_HIT_KNOCKBACK_MULTIPLIER;

		mHitstunTimer = hitstun * BLOCKED_HIT_HITSTUN_MULTIPLIER;

		// A hurting shield damages the pawn that hit it. The attacker is in front, so the knockback goes the way this pawn faces.
		if (shieldHurts)
		{
			if (auto* attacker = dynamic_cast<Pawn*>(&causer))
				attacker->takeDamage(mDamage * damageMultiplier, *this, { this->knockbackVelocity.x * getFacingDirection(), this->knockbackVelocity.y });
		}

		return;
	}

	if (knockbackVelocity != sf::Vector2f())
		velocity = knockbackVelocity;
	
	mActionState = ActionState::Hurt;
	mHitstunTimer = hitstun;
	mRestartHurtAnimation = true;
	// A projectile sets its volley right after this call. Any other hurt lets every projectile through.
	mHurtVolley = 0;

	// Divide damage by resistance.
	damage /= mResistance;

	// Reduce health by damage, while not letting it go negative.
	mHealth -= (damage < mHealth) ? damage : mHealth;

	// Check if pawn is dead.
	if (mHealth <= 0)
		mActionState = ActionState::Dead;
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

		mHitListPerSwing.push_back(other.getID());

		// Hitting a shield from the front stops the attack slide. 
		// Hit pawn being pushed into wall stops the attack slide.	
		if ((other.getActionState() == ActionState::Shielded && other.isInFront(*this))
			|| other.wasPushedIntoWall()) 
		{
			mSlideBlocked = true;
			velocity.x = 0.f;
		}
	}
	else
	{
		if (getType() == PawnType::Enemy && mActionState == ActionState::Jumping)
			return;

		if (mContactCooldownTimer != sf::Time::Zero)
			return;

		mContactCooldownTimer = mContactCooldown;
	}

	// A damagebox hit uses the base damage and knockback, a contact hit uses the contact ones.
	const float damage = isDamageboxHit ? mDamage : contactDamage;
	const sf::Vector2f knockback = isDamageboxHit ? knockbackVelocity : contactKnockbackVelocity;

	// The knockback is set for a right-facing pawn, so its x is flipped when facing left.
	other.takeDamage(damage * damageMultiplier, *this, { knockback.x * getFacingDirection(), knockback.y });
}

void Pawn::executeAction(ActionID id)
{
	auto found = mActions.find(id);
	assert(found != mActions.end() && "No action with corresponding ID.");

#ifdef _DEBUG

	if (mHitstunTimer > sf::Time::Zero && mActionState == ActionState::Hurt)
	{
		setColor(sf::Color::Green);
		DEBUG_LOG_ONCE("Pawn named " << name << " is hitstun.\nCouldn't execute action.\n");
	}

#endif // _DEBUG

	mExecutedAction = id;
	found->second();
}

void Pawn::onCollision(SceneNode& other, CollisionSide side)
{
	Entity::onCollision(other, side);

	if (getCollisionTypeWith(other) == CollisionType::Block
		&& (side == CollisionSide::Right || side == CollisionSide::Left))
	{
		mPushedIntoWall = true;
	}

	if (getCollisionTypeWith(other) == CollisionType::Overlap)
	{
		if (other.collisionGroup == CollisionGroup::KillZone)
		{
			mHealth = 0.f;
			mActionState = ActionState::Dead;
		}
	}
}

void Pawn::updateCurrent(sf::Time dt)
{
	mExecutedAction = std::nullopt;

	updateTimers(dt);

	// Action handling is disabled if the timer isn't zero.
	if (mHitstunTimer == sf::Time::Zero && isAlive())
		handleActions();
	
	// Horizontal acceleration is set to zero in air when there is no move input
	if (!isGrounded() && mExecutedAction != ActionID::MoveLeft && mExecutedAction != ActionID::MoveRight)
			acceleration.x = 0.f;

	// Attack slide: accelerates towards the facing direction during the first damage frame of an attack.
	// The looping check skips the clip that was playing before the attack clip starts.
	if (mActionState == ActionState::Attacking && !mDamageFrames.empty() && !isAnimationLooping())
		acceleration.x = (!mSlideBlocked && getCurrentFrameIndex() == mDamageFrames.front()) ? getFacingDirection() * attackSlideAcceleration : 0.f;

	Entity::updateCurrent(dt);

	// updateAnimations has run inside Entity::updateCurrent, so the Hurt clip has already been restarted.
	mRestartHurtAnimation = false;

	// Projectile spawning. Each fire frame spawns once, even though it lasts several ticks.
	const int frame = getCurrentFrameIndex();
	if (mActionState == ActionState::Firing && frame != mLastFiredFrame
		&& std::find(mFireFrames.begin(), mFireFrames.end(), frame) != mFireFrames.end())
	{
		projectileComp.fire(mFireOffset);
		mLastFiredFrame = frame;
	}

	// If an animation is finished:
	if (isAnimationFinished())
	{
		// The pawn can't fire right after an attack either.
		if (mActionState == ActionState::Attacking)
			mFireCooldownTimer = fireCooldown;
		else if (mActionState == ActionState::Firing)
			mFireCooldownTimer = fireCooldown;

		resetClipFlags();
	}

	updateActionState();

	// Reset pushed into wall.
	if (velocity.x != 0.f)
		mPushedIntoWall = false;
}

void Pawn::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (mActionState == ActionState::Attacking && drawDamagebox)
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

void Pawn::updateTimers(sf::Time dt)
{
	// Hitstun timer.
	if (mHitstunTimer > sf::Time::Zero)
		mHitstunTimer -= (dt < mHitstunTimer) ? dt : mHitstunTimer;

	// Attack cooldown timer.
	if (mCooldownTimer > sf::Time::Zero)
		mCooldownTimer -= (dt < mCooldownTimer) ? dt : mCooldownTimer;

	// The attack cooldown starts whenever the pawn leaves Attacking: a finished attack, or one cut off by a jump or death.
	// An attack interrupted by a hit doesn't start it.
	// At this point mActionState still holds the last tick's final state.
	const bool isAttacking = mActionState == ActionState::Attacking;
	if (mWasAttacking && !isAttacking && mActionState != ActionState::Hurt)
		resetAttackCooldown();
	mWasAttacking = isAttacking;

	// Contact damage cooldown timer.
	if (mContactCooldownTimer > sf::Time::Zero)
		mContactCooldownTimer -= (dt < mContactCooldownTimer) ? dt : mContactCooldownTimer;

	// Fire cooldown timer. Paused while attacking, hurt or shielding.
	const bool firePaused = mActionState == ActionState::Attacking || mActionState == ActionState::Hurt
		|| mActionState == ActionState::RaisingShield || mActionState == ActionState::Shielded;
	if (!firePaused && mFireCooldownTimer > sf::Time::Zero)
		mFireCooldownTimer -= (dt < mFireCooldownTimer) ? dt : mFireCooldownTimer;
}

void Pawn::resetClipFlags()
{
	mFireFrames.clear();
	mLastFiredFrame = -1;
	mHitListPerSwing.clear();
	mSlideBlocked = false;
}

void Pawn::updateActionState()
{
	switch (mActionState)
	{
	case ActionState::Moving:
		if (!mExecutedAction.has_value())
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
	case ActionState::RaisingShield:
		if (isAnimationFinished())
			mActionState = ActionState::Shielded;

		break;
	case ActionState::Hurt:
		if (mHitstunTimer == sf::Time::Zero)
			mActionState = ActionState::Idle;

		break;
	}
}


// TEST ENTITY FUNCTIONS

TestEntity::TestEntity(const sf::Texture& texture)
	: Pawn(texture, PLAYER_FRAME_SIZE, PLAYER_HITBOX, PLAYER_MAX_HEALTH, {}, DEFAULT_STRING.data())
{
	collisionGroup = CollisionGroup::Player;
	hitstun = PLAYER_HITSTUN_DURATION;

	knockbackVelocity = PLAYER_KNOCKBACK_VELOCITY;
	attackSlideAcceleration = PLAYER_ATTACK_SLIDE_ACCELERATION;

	addAnimationClip(TestAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(TestAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f)));
	addAnimationClip(TestAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack2, AnimationClip(9, 8, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Attack3, AnimationClip(10, 9, sf::seconds(0.065f), false));
	addAnimationClip(TestAnimID::Hurt, AnimationClip(11, 3, hitstun / 3.f, false));
	addAnimationClip(TestAnimID::Dead, AnimationClip(12, 13, sf::seconds(0.1f), false));

	addAction(ActionID::MoveLeft, [this]()
		{
			acceleration.x = -PLAYER_ACCELERATION;
			setFacingDirection(-1);
			mActionState = ActionState::Moving;
		}
	);
	addAction(ActionID::MoveRight, [this]()
		{
			acceleration.x = PLAYER_ACCELERATION;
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
			mDamagebox = PLAYER_ATTACK_1_DAMAGEBOX;
			mDamageFrames = PLAYER_ATTACK_1_DAMAGE_FRAMES;
		}

		if (getAnimationClip<TestAnimID>() == TestAnimID::Attack1 && isAnimationFinished())
		{
			playAnimation(TestAnimID::Attack2, true);
			mDamagebox = PLAYER_ATTACK_2_DAMAGEBOX;
			mDamageFrames = PLAYER_ATTACK_2_DAMAGE_FRAMES;
		}

		if (getAnimationClip<TestAnimID>() == TestAnimID::Attack2 && isAnimationFinished())
		{
			playAnimation(TestAnimID::Attack3, true);
			mDamagebox = PLAYER_ATTACK_3_DAMAGEBOX;
			mDamageFrames = PLAYER_ATTACK_3_DAMAGE_FRAMES;
		}
	}

	if (mActionState == ActionState::Hurt)
		playAnimation(TestAnimID::Hurt, mRestartHurtAnimation);

	if (mActionState == ActionState::Dead)
		playAnimation(TestAnimID::Dead);
}