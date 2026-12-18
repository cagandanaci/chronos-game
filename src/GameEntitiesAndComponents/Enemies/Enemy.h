#pragma once

#include "Pawn.h"
#include "Constants.h"

#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					ENEMY ABSTRACT CLASS
*===============================================================
*/

// Used until player is implemented.
using Player = TestEntity;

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

	virtual PawnType getType() const override;

	virtual void onCollision(SceneNode& other, CollisionSide side) override;

	/*===========================================
	*				ENEMY BEHAVIOR
	===========================================*/

	// Returns the behavior of the enemy.
	BehaviorState getBehavior() const;

	// Returns true if enemy is in patrol zone.
	bool isInPatrolZone() const;

	// Sets the zone origin, moves all the zones accordingly with that origin as their center.
	void setZoneOrigin(sf::Vector2f origin);

	// Sets the size of the detection zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Detection Zone <= Ranged Zone < EngageZone
	void setDetectionZoneSize(sf::Vector2f size);
	// Sets the size of the engage zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Detection Zone <= Ranged Zone < EngageZone
	void setEngagetZoneSize(sf::Vector2f size);
	// Sets the size of the attack zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Detection Zone <= Ranged Zone < EngageZone
	void setAttackZoneSize(sf::Vector2f size);
	// Sets the size of the ranged zone. Code is asserted so that it will follow the rule:
	// Attack Zone <= Detection Zone <= Ranged Zone < EngageZone
	void setRangedZoneSize(sf::Vector2f size);

	// Returns the detection zone.
	// If player is found in this zone while BehaviorState is Patrol, it becomes Engage.
	sf::FloatRect getDetectionZone() const;
	// Returns the engage zone.
	// If player can't be found in this zone while enemy's BehaviorState is Engage, it becomes Patrol.
	sf::FloatRect getEngagetZone() const;
	// Returns the attack zone.
	// When player enters this zone it enters Attack state, and enters 
	// either Engage or Patrol depending on if it's in Engage Zone or not.
	sf::FloatRect getAttackZone() const;
	// Returns the ranged zone.
	// While player is in this zone, if rangedEnabled is true, enemy attacks player with projectiles.
	sf::FloatRect getRangedZone() const;

	// Returns the zone entered in the argument transformed with Enemy's world transform.
	sf::FloatRect getZoneInWorld(sf::FloatRect zone) const;

	// Returns true if player in the direction enemy is facing towards and if player is in the zone.
	bool isPlayerInSight(sf::FloatRect zone) const;

	// Updates the entity. Call Pawn::updateCurrent in derived classes if overridden.
	virtual void updateCurrent(sf::Time dt) override;

private:
	// Asserts the zone rule on both axes: Attack Zone <= Detection Zone <= Ranged Zone < Engage Zone.
	// Called in beginPlayCurrent and in every zone size setter.
	void assertZoneRule() const;

	// Returns true if player is in the zone.
	bool isPlayerInZone(sf::FloatRect zone) const;

	virtual void beginPlayCurrent() override;

	// Updates the behavior of the enemy.
	void updateBehavior(sf::Time dt);

	// Returns true if the enemy can enter the Shield behavior state now.
	// It returns false if shield is disabled,
	// Player is in attack zone,
	// Action state is not firing and
	// If melee is disabled, until melee and shield mechanics are properly implemented.
	bool shouldEnterShield() const;

	virtual void handleActions() override;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:
	// Enum class that defines the behavior states.
	// (RangedAttack is only for some enemies and its relation to other states is TBD)
	// (Shield is only for enemies with shieldEnabled true and meleeEnabled false, shield for melee enemies is TBD)
	enum class BehaviorState { Patrol, Engage, Attack, RangedAttack, Shield };

	// Allows the enemy to attack at close range if the player is in attack zone.
	bool meleeEnabled = true;
	// Allows the enemy to shoot projectiles if player is in sight and in ranged zone.
	bool rangedEnabled = false;
	// Allows the enemy to raise a shield when the player is in its attack zone. Only works if meleeEnabled is false for now.
	bool shieldEnabled = false;
	// If true, the shield raise animation plays before the shield is up. If false, the shield is up right away.
	bool hasShieldRaiseAnimation = false;
	// The time it takes for the enemy to start raising its shield after the player enters its attack zone.
	// The timer only resets when the enemy enters Patrol.
	sf::Time shieldReactionTime = DEFAULT_ENEMY_SHIELD_REACTION_TIME;
	// The position of enemy patrol zone's center. It's initialized to enemy's spawn position.
	float patrolCenter;
	// The radius of enemy patrol zone.
	float patrolRadius = DEFAULT_ENEMY_PATROL_RADIUS;

private:
	// mBehaviorState holds the behavior enemy tracks
	BehaviorState mBehaviorState = BehaviorState::Patrol;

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
	// While player is in this zone, if enemy's rangedEnabled is true, 
	// enemy attacks player with projectiles.
	sf::FloatRect mRangedZone = DEFAULT_ENEMY_RANGED_ZONE;

	// The pointer to the player for enemy to track its movement.
	const Player* mPlayer;

	// Counts down while the player is in the attack zone. When it reaches zero, the enemy can shield.
	sf::Time mShieldReactionTimer = DEFAULT_ENEMY_SHIELD_REACTION_TIME;
};
