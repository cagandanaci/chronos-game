#pragma once

#include "Pawn.h"

/*
*===============================================================
*					ENEMY ABSTRACT CLASS
*===============================================================
*/

// Used until enemy is created
class Player : public Pawn
{

};

class Enemy : public Pawn
{
public:
	Enemy(
		const sf::Texture& texture,
		sf::Vector2i frameSize,
		const Player* player,
		sf::FloatRect hitbox,
		sf::Vector2f zoneOrigin,
		sf::Time hitstunDuration = DEFAULT_ENEMY_HITSTUN_DURATION,
		float maxHealth = 100.f,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Enemy() = default;

	virtual Type getType() const override;

	/*===========================================
	*				ENEMY BEHAVIOUR
	===========================================*/

	bool isInPatrolZone() const;;

	// Sets the zone origin, moves all the zones accordingly with that origin as their center.
	void setZoneOrigin(sf::Vector2f origin);

	void setDetectionZoneSize(sf::Vector2f size);
	void setPursuitZoneSize(sf::Vector2f size);
	void setAttackZoneSize(sf::Vector2f size);

	// Returns the detection zone.
	// If player is found in this zone while BehaviourState is Patrol, it becomes Aggro.
	sf::FloatRect getDetectionZone() const;
	// Returns the pursuit zone.
	// If player can't be found in this zone while enemy's BehaviourState is Aggro, it becomes Patrol.
	sf::FloatRect getPursuitZone() const;
	// Returns the attack zone.
	// When player enters this zone it enters Attack state, and enters 
	// either Aggro or Patrol depending on if it's in Pursuit Zone or not.
	sf::FloatRect getAttackZone() const;

	// Enum class that defines the behaviour states.
	// (RangedAttack is only for some enemies and its relation to other states is TBD)
	enum class BehaviourState { Patrol, Return, Aggro, Attack, RangedAttack };

	// behaviourState holds the behavior enemy tracks
	BehaviourState behaviourState = BehaviourState::Patrol;

	// The position of enemy patrol zone's center. It's initialized to enemy's spawn position.
	float patrolCenter;
	// The radius of enemy patrol zone.
	float patrolRadius = DEFAULT_ENEMY_PATROL_RADIUS;

private:
	// The center of all zones enemy uses for its AI.
	sf::Vector2f mZoneOrigin;

	// If player is found in this zone while BehaviourState is Patrol, it becomes Aggro.
	sf::FloatRect mDetectionZone = DEFAULT_ENEMY_DETECTION_ZONE;
	// If player can't be found in this zone while enemy's BehaviourState is Aggro, 
	// it becomes Patrol if Enemy is in Patrol Area, and Return otherwise.
	sf::FloatRect mPursuitZone = DEFAULT_ENEMY_PURSUIT_ZONE;
	// When player enters this zone it enters Attack state, and enters 
	// either Aggro or Patrol depending on if it's in Pursuit Zone or not.
	sf::FloatRect mAttackZone = DEFAULT_ENEMY_ATTACK_ZONE;

	// Returns true if player is in the zone.
	bool isPlayerInZone(sf::FloatRect zone);

	// Updates the behaviour of the enemy.
	void updateBehaviour();

	// Handles what action to call depending on the behaviour.
	virtual void handleActions() override;

	// Updates the entity. Call Pawn::updateCurrent in derived classes if overridden.
	virtual void updateCurrent(sf::Time dt) override;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	const Player* mPlayer;
};
