#pragma once

#include "World.h"
#include "Room.h"
#include "Player.h"
#include "Upgrade.h"

struct PlaythroughData
{
	std::vector<RoomID> clearedRooms;
	std::vector<PermUpgrade::Data> permUpgrades;
	unsigned int permUpgradeSlots;

	void update(const World* world);
};

struct GameSave
{
	PlaythroughData playthroughData;

	// True once the game has been played with this save.
	bool saveProgressed = false;

	RoomID currentRoomID = static_cast<RoomID>(0);
	float heals = PLAYER_MAX_HEALS;
	std::vector<TempUpgrade::Data> tempUpgrades;

	void update(const World* world);
};