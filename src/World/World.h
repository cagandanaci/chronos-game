#pragma once

#include "ResourceManager.h"
#include "Room.h"

#include <memory>
#include <set>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						WORLD CLASS
*===============================================================
*/

class GameSave;

class World
{
public:
	explicit World(sf::RenderWindow& window, const TextureManager& textureManager, GameSave& gameSave);

	// Deleted copy constructors.
	World(const World&) = delete;
	World& operator=(const World&) = delete;

	void processEvents(const sf::Event& event);
	void update(sf::Time dt);
	void render();
	bool levelComplete() const { return mLevelComplete; }
	// Returns true once every enemy in the current room is dead.
	bool isRoomCleared() const;

	// Returns the players health. Returns 0 if player is dead.
	// Returns PLAYER_MAX_HEALTH if mPlayer is nullptr.
	float getPlayerHealth() const;
	// Returns the player's max health. Returns PLAYER_MAX_HEALTH if mPlayer is nullptr.
	float getPlayerMaxHealth() const;
	// Returns the heal count of the player.
	int getPlayerHealCount() const;
	// Return the upgrades that the player holds.
	const std::vector<TempUpgrade::Data>& getPlayerTempUpgrades() const;
	const std::vector<PermUpgrade::Data>& getPlayerPermUpgrades() const;
	unsigned int getPlayerPermUpgradeSlots() const;
	// Returns true while the player's health is above zero.
	bool isPlayerAlive() const;
	// Returns true once the player is dead and its death animation has finished.
	bool isPlayerDeathFinished() const;

	// Returns true if the room has a boss, even if the boss is dead.
	bool hasBoss() const;
	// Returns the bosses health. Returns -1 if boss is dead, which can be used to remove the boss health bar.
	// Returns -1 if there is mBoss is nullptr.
	float getBossHealth() const;
	// Returns the boss's max health, even if the boss is dead. Returns -1 if mBoss is nullptr.
	float getBossMaxHealth() const;
	// Returns true while the boss' health is above zero.
	bool isBossAlive() const;
	// Returns true once the boss has entered the view, even if it left the view or died afterwards.
	bool hasBossEnteredView() const;

private:
	// Centers the camera on the player.
	void updateView();

	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	sf::RenderWindow& mWindow;
	sf::View mWorldView;					// Camera
	const TextureManager& mTextureManager;
	GameSave& mGameSave;

	std::unique_ptr<Room> mRoom;
	unsigned mLevelNumber = 1;
	std::set<unsigned> mClearedLevels;
	bool mLevelComplete = false;
};
