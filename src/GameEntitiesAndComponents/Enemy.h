#pragma once

#include "Pawn.h"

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
		sf::Time hitstunDuration = DEFAULT_ENEMY_HITSTUN_DURATION,
		float maxHealth = 100.f,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Enemy() = default;

	virtual Type getType() const override;

	virtual void onCollision(const SceneNode& other, CollisionSide side) override;

	/*===========================================
	*				ENEMY BEHAVIOR
	===========================================*/

	// Returns the behavior of the enemy.
	BehaviorState getBehavior() const;

	// Returns true if enemy is in patrol zone.
	bool isInPatrolZone() const;;

	// Sets the zone origin, moves all the zones accordingly with that origin as their center.
	void setZoneOrigin(sf::Vector2f origin);

	void setDetectionZoneSize(sf::Vector2f size);
	void setPursuitZoneSize(sf::Vector2f size);
	void setAttackZoneSize(sf::Vector2f size);

	// Returns the zone entered in the argument transformed with Enemy's world transform.
	sf::FloatRect getZoneInWorld(sf::FloatRect zone) const;

	// Returns the detection zone.
	// If player is found in this zone while BehaviorState is Patrol, it becomes Aggro.
	sf::FloatRect getDetectionZone() const;
	// Returns the pursuit zone.
	// If player can't be found in this zone while enemy's BehaviorState is Aggro, it becomes Patrol.
	sf::FloatRect getPursuitZone() const;
	// Returns the attack zone.
	// When player enters this zone it enters Attack state, and enters 
	// either Aggro or Patrol depending on if it's in Pursuit Zone or not.
	sf::FloatRect getAttackZone() const;

	// Returns true if player is in the zone.
	bool isPlayerInZone(sf::FloatRect zone) const;

	// Updates the entity. Call Pawn::updateCurrent in derived classes if overridden.
	virtual void updateCurrent(sf::Time dt) override;

private:
	void beginPlayCurrent() override;

	// Updates the behavior of the enemy.
	void updateBehavior();

	void handleActions();

/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:
	// Enum class that defines the behavior states.
	// (RangedAttack is only for some enemies and its relation to other states is TBD)
	enum class BehaviorState { Patrol, Return, Aggro, Attack, RangedAttack };

	// The position of enemy patrol zone's center. It's initialized to enemy's spawn position.
	float patrolCenter;
	// The radius of enemy patrol zone.
	float patrolRadius = DEFAULT_ENEMY_PATROL_RADIUS;

private:
	// mBehaviorState holds the behavior enemy tracks
	BehaviorState mBehaviorState = BehaviorState::Patrol;

	// The center of all zones enemy uses for its AI. It uses local coordinates.
	sf::Vector2f mZoneOrigin;

	// If player is found in this zone while BehaviorState is Patrol, it becomes Aggro.
	sf::FloatRect mDetectionZone = DEFAULT_ENEMY_DETECTION_ZONE;
	// If player can't be found in this zone while enemy's BehaviorState is Aggro, 
	// it becomes Patrol if Enemy is in Patrol Area, and Return otherwise.
	sf::FloatRect mPursuitZone = DEFAULT_ENEMY_PURSUIT_ZONE;
	// When player enters this zone it enters Attack state, and enters 
	// either Aggro or Patrol depending on if it's in Pursuit Zone or not.
	sf::FloatRect mAttackZone = DEFAULT_ENEMY_ATTACK_ZONE;

	const Player* mPlayer;
};

class TestEnemy : public Enemy
{
public:
	TestEnemy(
		const sf::Texture& texture,
		const Player* player,
		sf::Vector2i frameSize = { 128, 128 },
		sf::FloatRect hitbox = { { 20.f, 65.f }, { 30.f, 63.f } },
		sf::Vector2f zoneOrigin = { 25.f, 68.f },
		sf::Time hitstunDuration = DEFAULT_ENEMY_HITSTUN_DURATION,
		float maxHealth = 100.f,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~TestEnemy() = default;

	enum class AnimID
	{
		Walk,
		Attack,
		Hurt,
		Dead
	};

private:
	virtual void updateAnimations() override;
};