#include "Pawn.h"
#include "Player.h"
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
	setSpriteOrigin({ hitbox.getCenter().x, hitbox.position.y + hitbox.size.y });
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
	mPlayedSoundThisAttack = false;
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

void Pawn::takeDamage(float damage, SceneNode& causer, sf::Vector2f knockbackVelocity, const std::vector<SoundID>& attackerHitSounds)
{
	assert(damage >= 0 && "Damage can't be negative");

	if (auto player = dynamic_cast<Player*>(&causer))
	{
		if (player->godMode)
			mActionState = ActionState::Idle;
	}

	if (invincible)
		return;

	assert(knockbackResistance > 0.f && "Knockback resistance must be positive.");
	knockbackVelocity /= knockbackResistance;
	// Blocked hit: no damage, shorter hitstun and weaker horizontal knockback. The pawn stays Shielded.
	// This check is ignored if the causer is in god mode.
	if (mActionState == ActionState::Shielded && isInFront(causer))
	{
		SoundPlayer::playRandom(blockedSounds, getID(), getWorldPosition());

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

	// The hit interrupts whatever the pawn was doing, so its sounds are stopped too.
	SoundPlayer::stop(getID());
	SoundPlayer::playRandom(attackerHitSounds, causer.getID(), causer.getWorldPosition());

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

bool Pawn::onHit(Pawn& other, bool isDamageboxHit)
{
	if (isDamageboxHit)
	{
		auto foundInDamageFrames = std::find(mDamageFrames.begin(), mDamageFrames.end(), getCurrentFrameIndex());
		if (foundInDamageFrames == mDamageFrames.end())
			return false;

		auto foundInHitList = std::find(mHitListPerSwing.begin(), mHitListPerSwing.end(), other.getID());
		if (foundInHitList != mHitListPerSwing.end())
			return true;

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
			return false;

		if (mContactCooldownTimer != sf::Time::Zero)
			return false;

		mContactCooldownTimer = mContactCooldown;
	}

	// A damagebox hit uses the base damage and knockback, a contact hit uses the contact ones.
	const float damage = isDamageboxHit ? mDamage : contactDamage;
	const sf::Vector2f knockback = isDamageboxHit ? knockbackVelocity : contactKnockbackVelocity;

	// The knockback is set for a right-facing pawn, so its x is flipped when facing left.
	// Touching a pawn isn't an attack, so it doesn't use the hit sounds.
	other.takeDamage(
		damage * damageMultiplier,
		*this,
		{ knockback.x * getFacingDirection(), knockback.y },
		isDamageboxHit ? hitSounds : std::vector<SoundID>()
	);
	return true;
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

void Pawn::onCollision(SceneNode& other, CollisionSide side, float push)
{
	Entity::onCollision(other, side, push);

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

	if (mActionState == ActionState::Dead)
		collisionGroup = CollisionGroup::DeadPawn;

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

	const int frame = getCurrentFrameIndex();

	if (mActionState == ActionState::Attacking && !mPlayedSoundThisAttack && !mDamageFrames.empty())
	{
		// The attack sound starts one frame before the first damage frame, or on the first frame of the animation.
		const int soundFrame = playSoundOnFirstDamageFrame ? std::max(mDamageFrames.front() - 1, 0) : 0;

		if (frame == soundFrame)
		{
			SoundPlayer::playRandom(attackSounds, getID(), getWorldPosition(), PAWN_ATTACK_SOUND_VOLUME);
			mPlayedSoundThisAttack = true;
		}
	}

	// Projectile spawning. Each fire frame spawns once, even though it lasts several ticks.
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
