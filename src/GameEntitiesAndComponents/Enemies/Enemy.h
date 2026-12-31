#pragma once

#include "Pawn.h"
#include "Player.h"
#include "Constants.h"

#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						ENEMY DATA STRUCT
*===============================================================
*/

enum class EnemyType { Knight, Minotaur, Wizard, Robot, BossRobot };

// Everything a room needs to create an enemy, except the player.
struct EnemyData
{
	EnemyType type = EnemyType::Knight;

	// The world position of the enemy's feet, the bottom center of its hitbox.
	sf::Vector2f position;
	sf::Vector2f scale = { 1.f, 1.f };

	// Left empty for enemies that don't shoot.
	ProjectileData projectileData;
};

/*
*===============================================================
*					ENEMY ABSTRACT CLASS
*===============================================================
*/

class Enemy : public Pawn
{
public:
	enum class BehaviorState;

	Enemy(
		const sf::Texture& texture,
		const Player* player,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		sf::Vector2f zoneOrigin,
		float maxHealth,
		ProjectileData projectileData = {},
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Enemy() = default;

	// Returns false unless overridden. The body of a boss stays until the room changes.
	virtual bool isBoss() const;

	virtual PawnType getType() const override;

	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	virtual void takeDamage(
		float damage,
		SceneNode& causer,
		sf::Vector2f knockbackVelocity = sf::Vector2f(),
		const std::vector<SoundID>& attackerHitSounds = {}
	) override;

	bool didJustDie() const;

	/*===========================================
	*				ENEMY BEHAVIOR
	===========================================*/

	// Returns the behavior of the enemy.
	BehaviorState getBehavior() const;

	// Returns true once the enemy's body should be removed from the room. Never true for bosses.
	bool isMarkedForRemoval() const;

	// Returns true if enemy is in patrol zone.
	bool isInPatrolZone() const;

	// Sets the zone origin, moves all the zones accordingly with that origin as their center.
	void setZoneOrigin(sf::Vector2f origin);

	// Sets the size of the detection zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone
	void setDetectionZoneSize(sf::Vector2f size);
	// Sets the size of the engage zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone
	void setEngageZoneSize(sf::Vector2f size);
	// Sets the size of the attack zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone
	void setAttackZoneSize(sf::Vector2f size);
	// Sets the size of the shield zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone
	void setShieldZoneSize(sf::Vector2f size);
	// Sets the size of the ranged zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone
	void setRangedZoneSize(sf::Vector2f size);
	// Sets the height of every zone at once and keeps their widths. Engage zone must be taller than the others.
	void setZoneHeights(float height, float engageHeight);

	// Returns the detection zone.
	// If player is found in this zone while BehaviorState is Patrol, it becomes Engage.
	sf::FloatRect getDetectionZone() const;
	// Returns the engage zone.
	// If player can't be found in this zone while enemy's BehaviorState is Engage, it becomes Patrol.
	sf::FloatRect getEngageZone() const;
	// Returns the attack zone.
	// When player enters this zone it enters Attack state, and enters 
	// either Engage or Patrol depending on if it's in Engage Zone or not.
	sf::FloatRect getAttackZone() const;
	// Returns the shield zone.
	// While player is in this zone, if shieldEnabled is true, enemy can raise its shield.
	sf::FloatRect getShieldZone() const;
	// Returns the ranged zone.
	// While player is in this zone, if rangedEnabled is true, enemy attacks player with projectiles.
	sf::FloatRect getRangedZone() const;

	// Returns the zone entered in the argument transformed with Enemy's world transform.
	sf::FloatRect getZoneInWorld(sf::FloatRect zone) const;

	// Returns true if player in the direction enemy is facing towards and if player is in the zone.
	bool isPlayerInSight(sf::FloatRect zone) const;

	// Checks if there is a floor ENEMY_LEDGE_PROBE_DISTANCE past the enemy's front foot. Called by the room after updateGrounded.
	void updateLedgeAhead(const std::vector<SceneNode*>& floors);

	// Returns the horizontal distance between the enemy and the player. Returns -1 if there is no player.
	float getPlayerDistanceX() const;

	// Updates the entity. Call Pawn::updateCurrent in derived classes if overridden.
	virtual void updateCurrent(sf::Time dt) override;

protected:

	// Counts down the pawn timers and the shield timers.
	virtual void updateTimers(sf::Time dt) override;

	// Also leaves Attacking and Firing when their animation finishes.
	virtual void updateActionState() override;

	// Updates the behavior of the enemy. Called at the start of handleActions.
	// Override it to change the priorities, and call Enemy::updateBehavior in the override.
	virtual void updateBehavior();

	// Handles which action to execute depending on the behavior.
	virtual void handleActions() override;

	// Returns true while an attack or a shot is playing. Behavior changes wait for it to finish, except the shield ones.
	bool isAttackingOrFiring() const;

	// Returns true if the enemy should lower its shield:
	// the shield lower timer is zero and the player isn't in the shield zone.
	// Override it to change when the shield is lowered.
	virtual bool shouldLowerShield() const;

private:
	// Asserts the zone rule on both axes: Attack Zone <= Shield Zone <= Detection Zone <= Ranged Zone < Engage Zone.
	// Called in beginPlayCurrent and in every zone size setter.
	void assertZoneRule() const;

	// Returns true if player is in the zone.
	bool isPlayerInZone(sf::FloatRect zone) const;

	// Returns true if the enemy keeps track of the player: canSeePlayerFromEverywhere is true or the player is in the engage zone.
	bool isPlayerTracked() const;

	virtual void beginPlayCurrent() override;

	// Returns true if the enemy can enter the Shield behavior state now.
	// Requires the player to be attacking inside the shield zone.
	bool shouldEnterShield() const;

	// Returns true if the enemy should cancel its attack and switch to Shield:
	// the enemy is attacking, the shield reaction timer is zero, the player is attacking
	// and the enemy's attack hasn't reached its first damage frame yet.
	bool shouldBypassToShield() const;


	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

public:
	// Enum class that defines the behavior states.
	// (RangedAttack is only for some enemies and its relation to other states is TBD)
	// (Shield is only for enemies with shieldEnabled true and meleeEnabled false, shield for melee enemies is TBD)
	// (Idle is only for enemies with canSeePlayerFromEverywhere true: they stand still instead of patrolling when there is no player to fight)
	enum class BehaviorState { Idle, Patrol, Engage, Attack, RangedAttack, Shield };

	// Allows the enemy to attack at close range if the player is in attack zone.
	bool meleeEnabled = true;
	// Allows the enemy to shoot projectiles if player is in sight and in ranged zone.
	bool rangedEnabled = false;
	// Allows the enemy to raise a shield when the player is in its shield zone. Only works if meleeEnabled is false for now.
	bool shieldEnabled = false;
	// The enemy always knows where the player is: it skips the detection check and never loses the player out of its engage zone.
	// The attack, shield and ranged zones still work normally. It never patrols: with no living player, it stands where it is.
	bool canSeePlayerFromEverywhere = false;
	// If true, the shield raise animation plays before the shield is up. If false, the shield is up right away.
	bool hasShieldRaiseAnimation = false;
	// The time it takes for the enemy to start raising its shield after the player enters its shield zone.
	// The timer resets whenever the shield is lowered.
	sf::Time shieldReactionTime = DEFAULT_ENEMY_SHIELD_REACTION_TIME;
	// If true, the shield reaction timer resets when the enemy gets hit.
	bool resetReactionTimeWhenHit = true;
	// The time the enemy keeps its shield up after the player leaves its shield zone.
	sf::Time shieldLowerTime = DEFAULT_ENEMY_SHIELD_LOWER_TIME;
	// The time the enemy stays red after it gets hit.
	sf::Time hitColorTime = DEFAULT_ENEMY_HIT_COLOR_DURATION;
	// The time the enemy's body stays after its death animation finishes.
	sf::Time bodyDuration = DEFAULT_ENEMY_BODY_DURATION;
	// The position of enemy patrol zone's center. It's initialized to enemy's spawn position,
	// and moves to where the enemy lands when it ends up on a higher or lower floor.
	sf::Vector2f patrolCenter;
	// The radius of enemy patrol zone.
	float patrolRadius = DEFAULT_ENEMY_PATROL_RADIUS;

protected:
	// mBehaviorState holds the behavior enemy tracks
	BehaviorState mBehaviorState = BehaviorState::Patrol;

	// The pointer to the player for enemy to track its movement.
	const Player* mPlayer;

	// The horizontal velocity the Jump action sets. Set it right before executing the action. Zero jumps in place.
	float mJumpVelocityX = 0.f;

private:
	// True when enemy died in this game tick, false if it's alive or died in a previous game tick.
	bool mJustDied = false;
	bool mWasAliveLastTick = true;
	// The center of all zones enemy uses for its AI. It uses local coordinates.
	sf::Vector2f mZoneOrigin;

	// If player is found in this zone while BehaviorState is Patrol, it becomes Engage.
	sf::FloatRect mDetectionZone = DEFAULT_ENEMY_DETECTION_ZONE;
	// If player can't be found in this zone while enemy's BehaviorState is Engage, 
	// it becomes Patrol if Enemy is in Patrol Area, and Return otherwise.
	sf::FloatRect mEngageZone = DEFAULT_ENEMY_ENGAGE_ZONE;
	// When player enters this zone it enters Attack state, and enters 
	// either Engage or Patrol depending on if it's in Engage Zone or not.
	sf::FloatRect mAttackZone = DEFAULT_ENEMY_ATTACK_ZONE;
	// While player is in this zone, if enemy's shieldEnabled is true, enemy can raise its shield.
	sf::FloatRect mShieldZone = DEFAULT_ENEMY_SHIELD_ZONE;
	// While player is in this zone, if enemy's rangedEnabled is true, 
	// enemy attacks player with projectiles.
	sf::FloatRect mRangedZone = DEFAULT_ENEMY_RANGED_ZONE;

	// Counts down while the player is in the shield zone. When it reaches zero, the enemy can shield.
	sf::Time mShieldReactionTimer = DEFAULT_ENEMY_SHIELD_REACTION_TIME;
	// Counts down while the shield is up and the player is out of the shield zone. When it reaches zero, the enemy can lower its shield.
	sf::Time mShieldLowerTimer = DEFAULT_ENEMY_SHIELD_LOWER_TIME;
	// Counts down while the enemy is red. The enemy's color is reset when it reaches zero.
	sf::Time mHitColorTimer = sf::Time::Zero;
	// Counts down after the death animation finishes. The enemy is marked for removal when it reaches zero.
	sf::Time mBodyTimer = DEFAULT_ENEMY_BODY_DURATION;
	bool mMarkedForRemoval = false;
	// True if the enemy is grounded and there is no floor past its front foot.
	bool mLedgeAhead = false;
	// True if the enemy was attacking in the last tick.
	bool mWasAttacking = false;
	// True if the enemy was raising or holding its shield in the last tick. Used to reset the shield lower timer when the shield is lowered.
	bool mWasShielding = false;
};
