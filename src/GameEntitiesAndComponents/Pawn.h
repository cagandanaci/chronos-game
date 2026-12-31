#pragma once

#include "Entity.h"
#include "ProjectileComponent.h"
#include "SoundPlayer.h"

#include <functional>
#include <optional>
#include <string>
#include <unordered_map>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					PAWN ABSTRACT CLASS
*===============================================================
*/

// TODO(Moustafa): Document the classes you have written so far with comments in the code:
// Player, Projectile, ProjectileComponent and AnimationComponent.
//
// Create a playReversed function for animation component by this weekend.

class Pawn : public Entity
{
public:

	// Returns the type of the pawn, it must be overridden for every derived class.
	virtual PawnType getType() const = 0;

	// Constructs the pawn, and sets the origin on the hitbox's center.
	Pawn(const sf::Texture& texture, sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		float maxHealth, ProjectileData projectileData, const std::string& name);

	virtual ~Pawn() = default;

	bool wasPushedIntoWall() const;

	/*===========================================
	*			HEALTH AND RESISTANCE
	===========================================*/

	// Returns the pawn's health.
	float getHealth() const;

	// Returns true if the entity is alive.
	bool isAlive() const;

	// Sets the pawn's health, it enforces the 0 <= health <= max health rule.
	void setHealth(float health);

	// It increases health by heal amount, it reduces it if healAmount is negative, it enforces the 0 <= health <= max health rule.
	void heal(float healAmount);

	// Returns the pawn's resistance to damage.
	float getResistance() const;

	// Sets the pawn's resistance to damage.
	void setResistance(float resistance);

	// Returns the pawn's base damage.
	float getDamage() const;

	/*===========================================
	*				 ATTACKING
	===========================================*/

	// Returns the damagebox of the pawn.
	sf::FloatRect getDamagebox() const;

	// Returns the active frames of the damagebox if attacking.
	const std::vector<int>& getDamageFrames() const;

	// Returns the current attack variant, from 1 to attackVariation. 0 before the first attack.
	int getAttackVariant() const;

	// Returns true if the hit consumes this contact, including an active that already hit this target.
	// Inactive damage frames return false.
	bool onHit(Pawn& other, bool isDamageboxHit = true);

	// Makes pawn take damage. Knocks back the pawn by replacing its speed with knockbackVelocity if it isn't a zero vector.
	// causer is the node that physically hit the pawn (the attacking pawn or a projectile).
	// While Shielded, a hit whose causer is in front of the pawn is blocked: no damage, a shorter hitstun and a weaker horizontal knockback.
	// If shieldHurts is true, a blocked hit from a pawn also damages and knocks back that pawn. Blocked projectiles hurt no one.
	// attackerHitSounds are the sounds of the attacker's hits, one of them is played if the hit isn't blocked.
	virtual void takeDamage(
		float damage,
		SceneNode& causer,
		sf::Vector2f knockbackVelocity = sf::Vector2f(),
		const std::vector<SoundID>& attackerHitSounds = {}
	);

	// Returns true if the causer is on the side the pawn is facing.
	bool isInFront(const SceneNode& causer) const;

	// Returns true if the attack cooldown is zero and the pawn isn't already attacking.
	// Override it to add conditions, and call the base version in the override.
	virtual bool canAttack() const;

	// Sets cooldown timer to cooldown duration.
	void resetAttackCooldown();

	// Returns true if there is a projectile texture, the fire cooldown is zero and the pawn isn't already firing.
	// Override it to add conditions, and call the base version in the override.
	virtual bool canFire() const;

	// Returns the current fire variant, from 1 to fireVariation. 0 before the first shot.
	int getFireVariant() const;

	// Returns the ID of the current volley: every projectile fired in one fire clip shares it. 0 before the first shot.
	unsigned int getVolleyID() const;

	// The volley whose projectile last hurt the pawn. 0 if the last hurt wasn't from a projectile.
	// While Hurt, only projectiles of this volley hit the pawn; the rest fly through it.
	unsigned int getHurtVolley() const;
	void setHurtVolley(unsigned int volleyID);

protected:
	// Should be called when pawn starts attacking.
	virtual void onAttackStart();

	// Picks the attack variant when an attack starts, from 1 to attackVariation. Random by default.
	// Override it to pick the variant by a condition, and call Pawn::chooseAttackVariant for the random pick.
	virtual int chooseAttackVariant() const;

	// Should be called when pawn starts firing.
	virtual void onFireStart();

	/*===========================================
	*			   ACTION STATES
	===========================================*/

public:
	// Action holds a function that gets called inside the execute action.
	// This function describes the behaviour of the pawn when that action is executed.
	using Action = std::function<void()>;

	enum class ActionID
	{
		MoveLeft,
		MoveRight,
		Jump,
		Slide,
		Attack,
		Fire,	// Fires with the canFire() check.
		RaiseShield,
		Heal,
	};

	enum class ActionState
	{
		Idle,
		Moving,
		Sliding,
		Jumping,
		Falling,
		Attacking,
		Firing,
		RaisingShield,	// Playing the shield raise animation. Hits aren't blocked yet.
		Shielded,		// The shield is up. Hits from the front are blocked.
		Hurt,
		Dead,
	};

	// Returns the current action state of the pawn.
	ActionState getActionState() const;

	// Returns the ID of the executed action in this game tick. Returns std::nullopt if no action was executed.
	std::optional<ActionID> getExecutedAction() const;

	// Executes the action of the corresponding action ID.
	void executeAction(ActionID id);

	/*===========================================
	*			      OVERRIDES
	===========================================*/

	// Handles what pawn will do on collision.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	// Updates the entity. Call Pawn::updateCurrent in derived classes if overridden.
	virtual void updateCurrent(sf::Time dt) override;

	// Draws the damagebox behind the entity if drawDamagebox is true, then draws the entity.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

protected:
	// Handles how actions will be applied. Is called inside the Pawn::updateCurrent.
	virtual void handleActions() = 0;

	// Adds the action to the map and makes the ID its key.
	void addAction(ActionID id, Action action);

	// Counts down every timer of the pawn. Called first in Pawn::updateCurrent, before handleActions.
	// Override it to add timers, and call Pawn::updateTimers in the override.
	virtual void updateTimers(sf::Time dt);

	// Leaves the action states that are over. Called last in Pawn::updateCurrent. Attacking and Firing are left to the derived classes.
	// Override it to leave other states, and call Pawn::updateActionState in the override.
	virtual void updateActionState();

private:
	// Resets the flags that only last for one animation clip. Called when a clip finishes.
	void resetClipFlags();

/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:
	// The time it takes to keep entity stunned on hit. Set it to zero if no stun is demanded.
	sf::Time hitstun = sf::Time::Zero;
	// The time it must pass before the pawn can attack again.
	sf::Time attackCooldown = sf::Time::Zero;
	// The time it must pass after a fire animation finishes before the pawn can fire again.
	sf::Time fireCooldown = DEFAULT_PAWN_FIRE_COOLDOWN;
	// The pawn's maximum health.
	float maxHealth;
	// Multiplies the base damage when the pawn hits another pawn. Zero means no damage.
	float damageMultiplier = 1.f;
	// The damage the pawn deals by touching another pawn, instead of its base damage. Also multiplied by damageMultiplier.
	float contactDamage = DEFAULT_PAWN_CONTACT_DAMAGE;
	// The velocity that the pawn sets other pawns' velocity as on hit, given for a right-facing pawn.
	// Its x is flipped automatically when the pawn faces left.
	sf::Vector2f knockbackVelocity = {};
	// Used instead of knockbackVelocity when the pawn hits another pawn by touching it. Flipped the same way.
	sf::Vector2f contactKnockbackVelocity = DEFAULT_PAWN_CONTACT_KNOCKBACK_VELOCITY;
	// The pawn's resistance to knockback. The knockback it takes is divided by it. Must be positive.
	float knockbackResistance = 1.f;
	// Disables entity from taking damage.
	bool invincible = false;
	// If true, a pawn whose hit this pawn blocks with its shield takes this pawn's damage and knockback.
	bool shieldHurts = false;
	// Number of attacks pawn can do.
	int attackVariation = 1;
	// Number of types of firing pawn can fire.
	int fireVariation = 1;
	// The acceleration towards the facing direction during the first damage frame of an attack. Zero means no slide.
	float attackSlideAcceleration = 0.f;
	// One of these is played when the pawn starts an attack. Silent if empty.
	std::vector<SoundID> attackSounds;
	// If true, the attack sound starts with the first damage frame (one frame before it). If false, it starts with the attack animation.
	bool playSoundOnFirstDamageFrame = true;
	// One of these is played when an attack of the pawn hits another pawn and isn't blocked. Silent if empty.
	std::vector<SoundID> hitSounds;
	// One of these is played when the pawn blocks a hit with its shield. Silent if empty.
	std::vector<SoundID> blockedSounds;
	// Draws the damagebox in red behind the hitbox and sprite. For debugging.
	bool drawDamagebox = false;

	// The projectile component allows the pawn to shoot projectiles.
	ProjectileComponent projectileComp;

protected:
	// Action State defines what action is being taken
	ActionState mActionState = ActionState::Idle;
	// The pawn's base damage. Derived classes set it, e.g. per attack variant.
	float mDamage = DEFAULT_PAWN_DAMAGE;
	// The damage box causes the pawn it collides with to take damage.
	// It should only be active in fitting frames, not the whole animation.
	sf::FloatRect mDamagebox;
	// The list of the frames it is active.
	// Should be updated in updateAnimations.
	std::vector<int> mDamageFrames;
	// Stores the IDs of every pawn hit in an attack animation.
	// Used in order to assure every pawn is only hit once by an animation, 
	// and not hit multiple times if the animation has multiple frames where 
	// the damage box is active.
	// It is cleared automatically by pawn when an animation is finished.
	std::vector<unsigned int> mHitListPerSwing;

	// The frames where a projectile is spawned, in ascending order. Each fire frame spawns one projectile.
	std::vector<int> mFireFrames;
	// The spawn offset of the projectile in frame pixels, given for a right-facing pawn. It is scaled with the pawn.
	sf::Vector2f mFireOffset = DEFAULT_PROJECTILE_OFFSET;
	// True for one animation update after an unblocked hit. Pass it to playAnimation for the Hurt clip, so a new hit restarts the clip.
	bool mRestartHurtAnimation = false;

private:
	// Stores the executed action in the last game tick.
	std::optional<ActionID> mExecutedAction = std::nullopt;
	// The pawn's health.
	float mHealth;
	// The pawn's resistance to damage. Damage is divided by it in takeDamage.
	float mResistance = 1;
	// Contact damage cooldown.
	sf::Time mContactCooldown = DEFAULT_PAWN_CONTACT_DAMAGE_COOLDOWN;
	// The timer that counts down hitstun.
	sf::Time mHitstunTimer = sf::Time::Zero;
	// The timer that counts down attack cooldown.
	sf::Time mCooldownTimer = sf::Time::Zero;
	// The timer that counts down contact damage cooldown. Separate from the attack cooldown.
	sf::Time mContactCooldownTimer = sf::Time::Zero;
	// True if the pawn was attacking in the last tick. Used to start the attack cooldown when the pawn leaves Attacking.
	bool mWasAttacking = false;
	// The timer that counts down fire cooldown. Starts when a fire animation finishes.
	sf::Time mFireCooldownTimer = sf::Time::Zero;
	// Map that stores every action while assigning a key to it.
	std::unordered_map<ActionID, Action> mActions;

	// True if the current attack hit a shielded pawn from the front. Stops the attack slide until the clip finishes.
	bool mSlideBlocked = false;
	// True if the current attack already played its sound, so it's only played once per attack.
	bool mPlayedSoundThisAttack = false;
	// True if the pawn is being pushed into a wall in this tick.
	bool mPushedIntoWall = false;
	// The attack variant currently being executed if attacking.
	int mCurrentAttackVariant = 0;
	// The fire variant currently being executed if firing.
	int mCurrentFireVariant = 0;
	// The fire frame that last spawned a projectile in the current clip. -1 if none.
	int mLastFiredFrame = -1;
	// The ID of the current volley. Set when a fire clip starts.
	unsigned int mVolleyID = 0;
	// The volley whose projectile last hurt the pawn. 0 if the last hurt wasn't from a projectile.
	unsigned int mHurtVolley = 0;
	// The next volley ID, shared by every pawn so that no two volleys get the same ID. 0 is never used.
	static inline unsigned int sNextVolleyID = 1;
};
