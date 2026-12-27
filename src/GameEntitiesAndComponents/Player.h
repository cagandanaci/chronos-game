#pragma once

#include "Pawn.h"
#include "Constants.h"

/*
*===============================================================
*						PLAYER CLASS
*===============================================================
*/

enum class PlayerAnimID
{
	Idle,
	Running,
	Jump,
	Fall,
	SlideStart,
	Slide,
	SlideEnd,
	Attack1,
	Attack2,
	Attack3,
	Hurt,
	Dead
};

class Player : public Pawn
{
public:
	explicit Player(
		const sf::Texture& texture,
		const std::string& name = "player"
	);

	virtual ~Player() = default;

	virtual PawnType getType() const override;

	virtual void updateCurrent(sf::Time dt) override;
	virtual void onCollision(SceneNode& other, CollisionSide side) override;

	bool godMode = false;
	int healCount = PLAYER_MAX_HEALS;

protected:
	virtual void handleActions() override;
	virtual void updateTimers(sf::Time dt) override;

private:
	virtual void updateAnimations() override;

	// Attack combo tracking (1 -> 2 -> 3 -> 1)
	int mAttackStep = 0; // 0: ready for Attack1, 1: Attack1, 2: Attack2, 3: Attack3
	sf::Time mComboWindowTimer = sf::Time::Zero;
	bool mInComboWindow = false;

	// Slide tracking
	sf::Time mSlideTimer = sf::Time::Zero;
	bool mSlideEnding = false;

	// Heal color feedback
	sf::Time mHealColorTimer = sf::Time::Zero;
};
