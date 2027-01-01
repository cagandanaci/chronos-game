#pragma once

#include <cassert>
#include <memory>
#include <string>
#include <unordered_map>
#include <utility>

#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>

/*
*===============================================================
*				RESOURCE MANAGER TEMPLATE CLASS
*===============================================================
*/

// This class stores the game's resources and provides access to them.

template <typename Resource, typename ID>
class ResourceManager
{
public:
	void load(ID id, const std::string& filepath);
	Resource& get(ID id);
	const Resource& get(ID id) const;

private:
	std::unordered_map<ID, std::unique_ptr<Resource>> mResourceList;
};

enum class TextureID
{
	Empty,
	BlackTexture,

	MenuBackground,
	Room1Background,
	Room1Floor,
	Room1LeftWall,
	Room1RightWall,
	Room2Background,
	Room2Floor,
	Room2LeftWall,
	Room2RightWall,
	RoomPlatform,
	BackgroundFiller1,

	Player,
	Knight,
	Wizard,
	Robot,
	BossRobot,
	Minotaur,

	Fireball,
	RobotBullet,

	DeathRayStart,
	DeathRay,

	Spikes,

	Teleporter,

	// Upgrades
	TempUpgrade,
	HealersWill,
	ShieldOfAtlas,
	LaserSword,

	// Buttons
	NormalButton,
	PressedButton,

	// Pop-ups
	PopUpPanels,

	// Bars
	HealthBarFrame,
	HealthBarInside,
	BossHealthBarFrame,
	BossHealthBarInside,

	// Symbols
	SyringeSymbol,
};

enum class FontID
{
	PixelOp,
	PixelOpBold,
};

enum class SoundID
{
	Confirm,
	Cancel,

	SwordAttack1,
	SwordAttack2,
	SwordHit1,
	SwordHit2,
	SwordHit3,
	HeavySwordAttack,
	MetalBlock1,
	MetalBlock2,
	MetalBlock3,
	FireballShoot,
	FireballHit,
	DeathRay,
	DeathRayHit,

	Pickup1,

	Death,
};

enum class MusicID
{
	Menu,
	Level1,
	Level2,
	Level2BossRoom
};

// Implementations

template<typename Resource, typename ID>
void ResourceManager<Resource, ID>::load(ID id, const std::string& filepath)
{
	auto resource = std::make_unique<Resource>(filepath);
	auto inserted = mResourceList.insert(std::make_pair(id, std::move(resource)));
	assert(inserted.second);
}

template<typename Resource, typename ID>
Resource& ResourceManager<Resource, ID>::get(ID id)
{
	auto found = mResourceList.find(id);
	assert(found != mResourceList.end());

	return *found->second;
}

template<typename Resource, typename Identifier>
const Resource& ResourceManager<Resource, Identifier>::get(Identifier id) const
{
	auto found = mResourceList.find(id);
	assert(found != mResourceList.end());

	return *found->second;
}

// Aliases

using TextureManager = ResourceManager<sf::Texture, TextureID>;

using FontManager = ResourceManager<sf::Font, FontID>;

using SoundBufferManager = ResourceManager<sf::SoundBuffer, SoundID>;

using MusicManager = ResourceManager<sf::Music, MusicID>;
