#include "World.h"
#include "Constants.h"

#include <memory>
#include <utility>

namespace
{
	// Temporary: builds a test room until the levels can provide the room data.
	RoomData makeTestRoomData(const TextureManager& textureManager)
	{
		RoomData data;

		// The room is the size of the 2x scaled room background.
		const sf::Vector2f backgroundSize = sf::Vector2f(textureManager.get(TextureID::Room1Background).getSize()) * 2.f;
		data.bounds = sf::FloatRect({ 0.f, -backgroundSize.y }, backgroundSize);
		data.playerSpawn = ROOM_1_PLAYER_SPAWN;

		// Transparent collidable platforms.
		auto addPlatform = [&](sf::Vector2f position, sf::Vector2f scale)
			{
				auto platform = std::make_unique<SpriteNode>(textureManager.get(TextureID::Empty), SceneNode::CollisionGroup::Platform);
				platform->setPosition(position);
				platform->setScale(scale);
				data.spriteNodes.push_back(std::move(platform));
			};

		addPlatform({ -200.f, 1192.f }, { 200.f, 1.f });					// Floor
		addPlatform({ 0.f, 0.f }, { 2.f, 300.f });							// Left wall
		addPlatform({ backgroundSize.x - 24.f, 0.f }, { 2.f, 300.f });		// Right wall

		return data;
	}
}

World::World(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mWorldView(window.getDefaultView()),
	mTextureManager(textureManager),
	mRoom(window, textureManager, makeTestRoomData(textureManager))
{
	mWorldView.zoom(1.75f);
	updateView();
}

void World::processEvents(const sf::Event& event)
{
	mRoom.processEvents(event);
}

void World::update(sf::Time dt)
{
	mRoom.update(dt);

	updateView();
	mRoom.checkBossEnteredView({ mWorldView.getCenter() - mWorldView.getSize() / 2.f, mWorldView.getSize() });
}

void World::render()
{
	mWindow.setView(mWorldView);
	mRoom.draw();
}

void World::updateView()
{
	sf::Vector2f viewCenter = mRoom.getPlayerCenter() + sf::Vector2f(0.f, -250.f);
	mWorldView.setCenter(viewCenter);
}

float World::getPlayerHealth() const
{
	return mRoom.getPlayerHealth();
}

float World::getPlayerMaxHealth() const
{
	return mRoom.getPlayerMaxHealth();
}

int World::getPlayerHealCount() const
{
	return mRoom.getPlayerHealCount();
}

const std::vector<TempUpgrade::Data>& World::getPlayerTempUpgrades() const
{
	return mRoom.getPlayerTempUpgrades();
}

const std::vector<PermUpgrade::Data>& World::getPlayerPermUpgrades() const
{
	return mRoom.getPlayerPermUpgrades();
}

bool World::isPlayerAlive() const
{
	return mRoom.isPlayerAlive();
}

bool World::isPlayerDeathFinished() const
{
	return mRoom.isPlayerDeathFinished();
}

bool World::hasBoss() const
{
	return mRoom.hasBoss();
}

float World::getBossHealth() const
{
	return mRoom.getBossHealth();
}

float World::getBossMaxHealth() const
{
	return mRoom.getBossMaxHealth();
}

bool World::isBossAlive() const
{
	return mRoom.isBossAlive();
}

bool World::hasBossEnteredView() const
{
	return mRoom.hasBossEnteredView();
}
