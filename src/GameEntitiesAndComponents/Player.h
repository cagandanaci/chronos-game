#pragma once

#include "Pawn.h"
#include "Upgrade.h"
#include "Constants.h"

/*
*===============================================================
*						PLAYER CLASS
*===============================================================
*/

// Animation clip identifiers for the Player sprite sheet.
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

// Represents the user-controlled protagonist.
// Handles player input, movement, jumping, sliding, 3-hit attack combos, healing, upgrades, and debug god mode.
class Player : public Pawn
{
public:
	// Constructs the player with its sprite sheet texture and an optional scene node name.
	explicit Player(
		const sf::Texture& texture,
		const std::string& name = "player"
	);

	virtual ~Player() = default;

	// Returns PawnType::Player to identify this pawn in collisions and gameplay checks.
	virtual PawnType getType() const override;

	// Updates player timers, upgrades, input-driven actions, god mode behavior, and heal color feedback each frame.
	virtual void updateCurrent(sf::Time dt) override;

	// Handles collisions with the world and other nodes; transitions to Falling when hitting a ceiling during a jump.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	// Adds a temporary upgrade to the player's active temporary upgrade list.
	void addUpgrade(TempUpgrade::Data upgrade);

	// Adds a permanent upgrade to the player's permanent upgrade list.
	void addUpgrade(PermUpgrade::Data upgrade);

	// Removes all currently active temporary upgrades from the player.
	void clearTempUpgrades();

	// Returns a read-only reference to the player's active temporary upgrades.
	const std::vector<TempUpgrade::Data>& getTempUpgrades() const;

	// Returns a read-only reference to the player's acquired permanent upgrades.
	const std::vector<PermUpgrade::Data>& getPermUpgrades() const;

protected:
	// Reads player input via the Input namespace and dispatches the corresponding Pawn actions.
	virtual void handleActions() override;

	// Counts down player-specific timers (combo window, slide duration, and heal color feedback).
	virtual void updateTimers(sf::Time dt) override;

private:
	// Holds the derived gameplay values that temporary and permanent upgrades modify.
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

	// Applies the effect of a temporary upgrade on the given stats. Called for every upgrade in every tick.
	void applyUpgrade(TempUpgrade::Type type, Stats& stats) const;

	// Applies the effect of a permanent upgrade on the given stats. Called for every upgrade in every tick.
	void applyUpgrade(PermUpgrade::Type type, Stats& stats) const;

	// Selects and plays the appropriate PlayerAnimID clip based on the current action state and combo/slide progress.
	virtual void updateAnimations() override;

public:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	// For debugging: disables gravity and collisions, enables invincibility, and increases movement speed.
	bool godMode = false;
	// The number of heals the player has remaining.
	int healCount = PLAYER_MAX_HEALS;
	// The number of permanent upgrades the player can hold.
	unsigned permanentUpgradeSlots = 1;

private:
	// Current step in the attack combo sequence (0: ready for Attack1, 1: Attack1, 2: Attack2, 3: Attack3).
	int mAttackStep = 0;
	// Counts down the remaining time to chain into the next attack in the combo.
	sf::Time mComboWindowTimer = sf::Time::Zero;
	// True while the player is allowed to trigger the next combo attack.
	bool mInComboWindow = false;

	// Counts down the remaining active duration of the current slide.
	sf::Time mSlideTimer = sf::Time::Zero;
	// True while the slide-end transition animation is playing.
	bool mSlideEnding = false;

	// Counts down the remaining duration of the green color overlay after healing.
	sf::Time mHealColorTimer = sf::Time::Zero;

	// Lists of the temporary upgrades the player holds.
	std::vector<TempUpgrade::Data> mTempUpgrades;
	// Lists of the permanent upgrades the player holds.
	std::vector<PermUpgrade::Data> mPermUpgrades;

	// The base stats without any upgrades applied.
	const Stats mBaseStats;
	// The effective stats calculated each tick with all active upgrades applied.
	Stats mStats;
};
