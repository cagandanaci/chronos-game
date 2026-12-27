#include "Upgrade.h"
#include "Player.h"

#include <cassert>

namespace
{
	TextureID getTextureID(PermUpgrade::Type type)
	{
		switch (type)
		{
		case PermUpgrade::Type::HealersWill:
			return TextureID::HealersWill;
		case PermUpgrade::Type::ShieldOfAtlas:
			return TextureID::ShieldOfAtlas;
		case PermUpgrade::Type::LaserSword:
			return TextureID::LaserSword;
		default:
			assert(false && "The upgrade type has no texture.");
			return TextureID::Empty;
		}
	}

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
}

Upgrade::Upgrade(const TextureManager& textureManager, TempUpgrade::Data data, const std::string& name)
	: Entity(textureManager.get(TextureID::TempUpgrade), TEMP_UPGRADE_FRAME_SIZE, TEMP_UPGRADE_HITBOX, name)
	, tempData(data)
	, permData{ PermUpgrade::Type::Null }
{
	collisionGroup = CollisionGroup::Upgrade;

	addAnimationClip(AnimID::Idle, AnimationClip(0, 1, sf::seconds(1.f)), true);

	switch (tempData.type)
	{
	case TempUpgrade::Type::IncreaseDamage:
		setColor(sf::Color::Red);
		break;
	case TempUpgrade::Type::IncreaseHeal:
		setColor(sf::Color::Green);
		break;
	case TempUpgrade::Type::IncreaseSpeed:
		setColor(sf::Color::Yellow);
		break;
	case TempUpgrade::Type::IncreaseResistance:
		setColor(sf::Color::Blue);
		break;
	case TempUpgrade::Type::Null:
		break;
	}
}

Upgrade::Upgrade(const TextureManager& textureManager, PermUpgrade::Data data, const std::string& name)
	: Entity(textureManager.get(getTextureID(data.type)), getFrameSize(data.type), ::getHitbox(data.type), name)
	, tempData{ TempUpgrade::Type::Null }
	, permData(data)
{
	collisionGroup = CollisionGroup::Upgrade;

	switch (permData.type)
	{
	case PermUpgrade::Type::HealersWill:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 6, sf::seconds(0.07f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 1, sf::seconds(1.f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 3, sf::seconds(0.07f), false));
		break;
	case PermUpgrade::Type::ShieldOfAtlas:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 6, sf::seconds(0.07f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 2, sf::seconds(0.3f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 6, sf::seconds(0.07f), false));
		break;
	case PermUpgrade::Type::LaserSword:
		addAnimationClip(AnimID::Initial, AnimationClip(0, 8, sf::seconds(0.06f), false), true);
		addAnimationClip(AnimID::Idle, AnimationClip(1, 1, sf::seconds(1.f)));
		addAnimationClip(AnimID::Removal, AnimationClip(2, 4, sf::seconds(0.06f), false));
		break;
	case PermUpgrade::Type::Null:
		break;
	}
}

void Upgrade::onCollision(SceneNode& other, CollisionSide side)
{
	Entity::onCollision(other, side);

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
