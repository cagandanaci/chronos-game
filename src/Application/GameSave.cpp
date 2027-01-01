#include "GameSave.h"

void PlaythroughData::update(const World* world)
{
	clearedRooms = {}; // This needs the ID of every room cleared at least once.
	permUpgrades = world->getPlayerPermUpgrades();
	permUpgradeSlots = world->getPlayerPermUpgradeSlots();
}

void GameSave::update(const World* world)
{
	playthroughData.update(world);

	saveProgressed = true;

	currentRoomID = RoomID::Room1x1; // This needs the ID of the current room.
	heals = world->getPlayerHealCount();
	tempUpgrades = world->getPlayerTempUpgrades();
}
