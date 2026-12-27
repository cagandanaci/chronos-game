#pragma once

#include "Entity.h"
#include "ProjectileComponent.h"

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

// TODO(Moustafa): Implement the Player class derived from the Pawn.
// Override all pure virtual functions of its abstract base classes (Pawn and Entity).
// Use all available ActionIDs to add actions.
//
// It is going to handle input directly, which will be fine for a project of our scale.
//
//	Controls:
// 
// A-D: Left-Right Movement if grounded, by setting acceleration.x to the player's 
//		acceleration. Create a default value for it and for the max speed and then
//		add it to Constants.h, you can use the current entity defaults as I have been 
//		testing them with Player in mind.
// 
// Space: Jump if grounded, by setting velocity.y to the player's jump velocity. Also create 
//		a default. Jumping should start the jump animation, and when that animation ends the 
//		falling animation should start and it should loop while the player is in air.
//
// Control: Slide if grounded and moving, by setting the velocity to max velocity 
//		and disabling deceleration during the slide. Enable invincible during it as well.
//		When slide action starts, the start slide animation should play. When that animation 
//		ends, slide animations should play. When slide is over, slide end animation plays.
//		After that the player goes on as usual. Invincibility can be disabled either before 
//		the slide end animation starts or after it ends.
//
// LMB: Attack if grounded on press, not held (unlike what test entity is currently doing).
//		Attack should set acceleration to 0 and disable all other actions including attack 
//		again while animation is continuing. When Attack1 animation ends, it keeps the last 
//		frame on for 1 second (add this as a constant too) and then switches to idle, during 
//		that last frame player will be able to execute new actions. If player attacks again, 
//		this time Attack2 animation plays. Same rules for it, after its animation ends the
//		sequence will now play Attack3, after that it's Attack1 again.
//
//		Every animation has its own damage (10, 15 and 20 in that order, set mDamage),
//		mDamagebox (see sheet notes) and mDamageFrames, the frames where the damagebox 
//		is active (also sheet notes). If an enemy is hit during an animation by the damagebox, 
//		Pawn::onHit will be called.
//
// Check the Pawn class, test the Player's physics and inputs after creating it with detailed test 
// cases. You can add temporary test platforms for it if necessary.
//
// Especially ActionStates and StateExitConditions should be checked. Give feedback if a mistake is caught.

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

	// Returns true if the hit consumes this contact, including an active swing
	// that already hit this target. Inactive damage frames return false.
	bool onHit(Pawn& other, bool isDamageboxHit = true);

	// Makes pawn take damage. Knocks back the pawn by replacing its speed with knockbackVelocity if it isn't a zero vector.
	// causer is the node that physically hit the pawn (the attacking pawn or a projectile).
	// While Shielded, a hit whose causer is in front of the pawn is blocked: no damage, a shorter hitstun and a weaker horizontal knockback.
	// If shieldHurts is true, a blocked hit from a pawn also damages and knocks back that pawn. Blocked projectiles hurt no one.
	virtual void takeDamage(float damage, SceneNode& causer, sf::Vector2f knockbackVelocity = sf::Vector2f());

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
	virtual void onCollision(SceneNode& other, CollisionSide side) override;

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

// AnimIDs that can be used are: Idle, Running, Attack1, Attack2, Attack3
class TestEntity : public Pawn
{
public:
	explicit TestEntity(const sf::Texture& texture);

	virtual PawnType getType() const override;

	virtual void updateCurrent(sf::Time dt) override;

	virtual void handleActions() override;

private:
	virtual void updateAnimations() override;
};

enum class TestAnimID
{
	Idle,
	Running,
	Attack1,
	Attack2,
	Attack3,
	Hurt,
	Dead
};
