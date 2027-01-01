#pragma once

#include "Pawn.h"
#include "Upgrade.h"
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
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	// Adds the upgrade asked in its parameter to the upgrade list of the player.
	void addUpgrade(TempUpgrade::Data upgrade);
	void addUpgrade(PermUpgrade::Data upgrade);

	void clearTempUpgrades();

	const std::vector<TempUpgrade::Data>& getTempUpgrades() const;
	const std::vector<PermUpgrade::Data>& getPermUpgrades() const;

protected:
	virtual void handleActions() override;
	virtual void updateTimers(sf::Time dt) override;

private:
	// The values that the upgrades have an effect on.
	struct Stats
	{
		float maxHealth = PLAYER_MAX_HEALTH;
		float maxMovementSpeed = DEFAULT_ENTITY_MAX_MOVEMENT_SPEED;
		float resistance = 1.f;
		float damageMultiplier = 1.f;
		float bonusDamage = 0.f;	// Added to the damage of every attack.
		float healMultiplier = 1.f;
	};

	// Removes the temporary upgrades whose durations are filled, and applies every upgrade held by the player.
	// The effects are applied on a copy of the base stats, the base stats never change.
	void updateUpgrades(sf::Time dt);

	// Applies the effect of the upgrade on the stats. Called for every upgrade in every tick.
	void applyUpgrade(TempUpgrade::Type type, Stats& stats) const;
	void applyUpgrade(PermUpgrade::Type type, Stats& stats) const;

	virtual void updateAnimations() override;

public:
/*==================================================================
*							MEMBER DATA
*=================================================================*/

	// For debugging.
	bool godMode = false;
	// The number of heals the player has.
	int healCount = PLAYER_MAX_HEALS;
	// The number of permanent upgrades player can get.
	unsigned permanentUpgradeSlots = 1;

private:
	// Attack combo tracking (1 -> 2 -> 3 -> 1)
	int mAttackStep = 0; // 0: ready for Attack1, 1: Attack1, 2: Attack2, 3: Attack3
	sf::Time mComboWindowTimer = sf::Time::Zero;
	bool mInComboWindow = false;

	// Slide tracking
	sf::Time mSlideTimer = sf::Time::Zero;
	bool mSlideEnding = false;

	// Heal color feedback
	sf::Time mHealColorTimer = sf::Time::Zero;

	// Lists of the temporary upgrades player holds.
	std::vector<TempUpgrade::Data> mTempUpgrades;
	// Lists of the permanent upgrades player holds.
	std::vector<PermUpgrade::Data> mPermUpgrades;

	// The stats without any upgrades.
	const Stats mBaseStats;
	// The stats with the upgrades applied.
	Stats mStats;
};
