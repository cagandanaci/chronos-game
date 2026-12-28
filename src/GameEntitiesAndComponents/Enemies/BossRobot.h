#pragma once

#include "Boss.h"
#include "SpriteNode.h"

/*
*===============================================================
*						BOSS ROBOT CLASS
*===============================================================
*/

class BossRobot : public Boss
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
	// While the death ray is on cooldown, the enemy behavior applies, but the boss stands still instead of following the player.
	// It can also choose to charge while it's idle.
	virtual void updateBehavior() override;

	// Only moves towards the charge target while charging.
	virtual void handleActions() override;

	// Rolls the chance to charge if the boss can charge and the decision cooldown is over. Every roll restarts the cooldown.
	bool shouldCharge();

	// Charges to the jump point on the player's side. The direction doesn't change during the charge.
	void startCharge();
	void endCharge();

	// Returns the jump point on the player's side.
	float getChargeTarget() const;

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

	bool mCharging = false;
	// The x position where the charge ends.
	float mChargeTarget = 0.f;
	// +1 is right, -1 is left.
	float mChargeDirection = 1.f;
	// Counts down to the next decision to charge or not.
	sf::Time mChargeDecisionTimer = BOSS_ROBOT_CHARGE_DECISION_COOLDOWN;
};