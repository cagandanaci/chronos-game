#pragma once

#include "Enemy.h"

class Knight : public Enemy
{
public:
	Knight(
		const sf::Texture& texture,
		const Player* player,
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