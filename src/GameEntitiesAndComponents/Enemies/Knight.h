#pragma once

#include "Enemy.h"

class Knight : public Enemy
{
public:
	Knight(
		const sf::Texture& texture,
		const Player* player,
		sf::Vector2i frameSize = KNIGHT_FRAME_SIZE,
		sf::FloatRect hitbox = KNIGHT_HITBOX,
		sf::Vector2f zoneOrigin = KNIGHT_ZONE_ORIGIN,
		float maxHealth = 100.f,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Knight() = default;

	enum class AnimID
	{
		Walk,
		Attack,
		Hurt,
		Dead,
		Idle
	};

private:
	virtual void updateAnimations() override;
};