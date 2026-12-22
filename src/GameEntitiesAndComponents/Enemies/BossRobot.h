#pragma once

#include "Enemy.h"
#include "SpriteNode.h"

/*
*===============================================================
*						BOSS ROBOT CLASS
*===============================================================
*/

class BossRobot : public Enemy
{
public:
	BossRobot(
		const sf::Texture& texture,
		const sf::Texture& deathRayStart,
		const sf::Texture& deathRay,
		const Player* player,
		std::pair<float, float> jumpPoints,
		ProjectileData projectileData,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~BossRobot() = default;

	enum class AnimID
	{
		Idle,
		Move,
		Shoot,
		ShieldRaise,
		Hurt,
		Dead,
		DeathRay,
		ShieldUp,
	};

	enum class RayAnimID
	{
		Start,
		Ray
	};

private:
	// Also updates the death ray nodes while the death ray is active.
	virtual void updateCurrent(sf::Time dt) override;

	// Draws the robot, then the death ray nodes in the sprite's local space while the death ray is active, so they flip with the facing.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

	// Returns true while attacking, from mDeathRayPlayFrame on.
	bool isDeathRayActive() const;

	virtual void updateTimers(sf::Time dt) override;

	// The death ray has priority: the boss attacks whenever it can, wherever the player is.
	// While the death ray is on cooldown, the enemy behavior applies.
	virtual void updateBehavior() override;

	// The boss never lowers its shield by itself. Once raised, it stays up until the boss jumps out of it.
	virtual bool shouldLowerShield() const override;

	virtual void onAttackStart() override;

	virtual void onFireStart() override;

	virtual void updateAnimations() override;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:
	// The left point boss jumps to.
	float leftJumpPoint;
	// The right point boss jumps to.
	float rightJumpPoint;
	// The time the boss keeps its shield up before it jumps out of it.
	sf::Time jumpReactionTime = BOSS_ROBOT_JUMP_REACTION_TIME;

private:
	// The frame where the death ray animation starts playing.
	int mDeathRayPlayFrame = BOSS_ROBOT_DEATH_RAY_PLAY_FRAME;
	// The start of the death ray.
	AnimatedSpriteNode mDeathRayStart;
	// The death ray.
	AnimatedSpriteNode mDeathRay;
	// The timer for jump reaction. Counts down while the shield is up, and resets otherwise.
	sf::Time mJumpReactionTimer = sf::Time::Zero;
};