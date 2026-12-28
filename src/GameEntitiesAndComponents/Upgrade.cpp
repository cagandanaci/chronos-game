#include "Upgrade.h"
#include "Player.h"

#include <algorithm>
#include <cassert>
#include <vector>

namespace
{
	sf::Vector2i getFrameSize(PermUpgrade::Type type)
	{
		switch (type)
		{
		case PermUpgrade::Type::HealersWill:
			return HEALERS_WILL_FRAME_SIZE;
		case PermUpgrade::Type::ShieldOfAtlas:
			return SHIELD_OF_ATLAS_FRAME_SIZE;
		case PermUpgrade::Type::LaserSword:
			return LASER_SWORD_FRAME_SIZE;
		default:
			return {};
		}
	}

	sf::FloatRect getHitbox(PermUpgrade::Type type)
	{
		switch (type)
		{
		case PermUpgrade::Type::HealersWill:
			return HEALERS_WILL_HITBOX;
		case PermUpgrade::Type::ShieldOfAtlas:
			return SHIELD_OF_ATLAS_HITBOX;
		case PermUpgrade::Type::LaserSword:
			return LASER_SWORD_HITBOX;
		default:
			return {};
		}
	}

	// Returns a random type that the player doesn't have.
	PermUpgrade::Type getRandomNewType(const Player* player)
	{
		assert(player && "Permanent upgrades need the player.");

		const std::vector<PermUpgrade::Data>& held = player->getPermUpgrades();
		std::vector<PermUpgrade::Type> newTypes;

		for (int i = 0; i < static_cast<int>(PermUpgrade::Type::Null); ++i)
		{
			const auto type = static_cast<PermUpgrade::Type>(i);
			const bool isHeld = std::any_of(held.begin(), held.end(),
				[type](const PermUpgrade::Data& upgrade) { return upgrade.type == type; });

			if (!isHeld)
				newTypes.push_back(type);
		}

		assert(!newTypes.empty() && "The player already has every permanent upgrade.");
		if (newTypes.empty())
			return PermUpgrade::Type::Null;

		return newTypes[randomInt(0, static_cast<int>(newTypes.size()) - 1)];
	}
}

sf::Time TempUpgrade::getDuration(Type type)
{
	return type == Type::IncreaseHeal ? TEMP_UPGRADE_HEAL_DURATION : DEFAULT_TEMP_UPGRADE_DURATION;
}

std::string TempUpgrade::getName(Type type)
{
	switch (type)
	{
	case Type::IncreaseDamage:
		return "Enhanced Strength";
	case Type::IncreaseHeal:
		return "Enhanced Healing";
	case Type::IncreaseSpeed:
		return "Enhanced Speed";
	case Type::IncreaseResistance:
		return "Enhanced Resistance";
	default:
		assert(false && "The upgrade type has no name.");
		return "";
	}
}

sf::Color TempUpgrade::getColor(Type type)
{
	switch (type)
	{
	case Type::IncreaseDamage:
		return sf::Color::Red;
	case Type::IncreaseHeal:
		return sf::Color::Green;
	case Type::IncreaseSpeed:
		return sf::Color::Yellow;
	case Type::IncreaseResistance:
		return sf::Color(90, 170, 255);
	default:
		assert(false && "The upgrade type has no color.");
		return sf::Color::White;
	}
}

TextureID PermUpgrade::getTextureID(Type type)
{
	switch (type)
	{
	case Type::HealersWill:
		return TextureID::HealersWill;
	case Type::ShieldOfAtlas:
		return TextureID::ShieldOfAtlas;
	case Type::LaserSword:
		return TextureID::LaserSword;
	default:
		assert(false && "The upgrade type has no texture.");
		return TextureID::Empty;
	}
}

sf::IntRect PermUpgrade::getIconRect(Type type)
{
	switch (type)
	{
	case Type::HealersWill:
		return HEALERS_WILL_ICON_RECT;
	case Type::ShieldOfAtlas:
		return SHIELD_OF_ATLAS_ICON_RECT;
	case Type::LaserSword:
		return LASER_SWORD_ICON_RECT;
	default:
		assert(false && "The upgrade type has no icon.");
		return {};
	}
}

Upgrade::Upgrade(const TextureManager& textureManager, TempUpgrade::Data data, const std::string& name)
	: Entity(textureManager.get(TextureID::TempUpgrade), TEMP_UPGRADE_FRAME_SIZE, TEMP_UPGRADE_HITBOX, name)
	, tempData(data)
	, permData{ PermUpgrade::Type::Null }
{
	collisionGroup = CollisionGroup::Upgrade;

	addAnimationClip(AnimID::Idle, AnimationClip(0, 1, sf::seconds(1.f)), true);

	setColor(TempUpgrade::getColor(tempData.type));
}

Upgrade::Upgrade(const TextureManager& textureManager, const Player* player, const std::string& name)
	: Upgrade(textureManager, PermUpgrade::Data{ getRandomNewType(player) }, name)
{
}

Upgrade::Upgrade(const TextureManager& textureManager, PermUpgrade::Data data, const std::string& name)
	: Entity(textureManager.get(PermUpgrade::getTextureID(data.type)), getFrameSize(data.type), ::getHitbox(data.type), name)
	, tempData{ TempUpgrade::Type::Null }
	, permData(data)
{
	collisionGroup = CollisionGroup::Upgrade;

	switch (permData.type)
	{
	case PermUpgrade::Type::HealersWill:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 6, sf::seconds(0.15f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 1, sf::seconds(1.f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 3, sf::seconds(0.15f), false));
		break;
	case PermUpgrade::Type::ShieldOfAtlas:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 6, sf::seconds(0.15f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 2, sf::seconds(0.6f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 6, sf::seconds(0.15f), false));
		break;
	case PermUpgrade::Type::LaserSword:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 8, sf::seconds(0.15f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 1, sf::seconds(1.f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 4, sf::seconds(0.15f), false));
		break;
	case PermUpgrade::Type::Null:
		break;
	}
}

void Upgrade::onCollision(SceneNode& other, CollisionSide side, float push)
{
	Entity::onCollision(other, side, push);

	if (mCollected)
		return;

	auto* player = dynamic_cast<Player*>(&other);
	if (!player)
		return;

	mCollected = true;

	if (tempData.type != TempUpgrade::Type::Null)
	{
		player->addUpgrade(tempData);
		mMarkedForRemoval = true;
	}
	if (permData.type != PermUpgrade::Type::Null)
		player->addUpgrade(permData);
}

bool Upgrade::isMarkedForRemoval() const
{
	return mMarkedForRemoval;
}

void Upgrade::updateAnimations()
{
	if (mCollected)
	{
		playAnimation(AnimID::Removal);

		if (getAnimationClip<AnimID>() == AnimID::Removal && isAnimationFinished())
			mMarkedForRemoval = true;
	}
	else if (getAnimationClip<AnimID>() == AnimID::Initial && isAnimationFinished())
		playAnimation(AnimID::Idle);
}
