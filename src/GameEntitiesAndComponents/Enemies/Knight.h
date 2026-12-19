#pragma once

#include "Enemy.h"
#include "Constants.h"

#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						KNIGHT CLASS
*===============================================================
*/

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
		Idle,
		ShieldUp,
	};

private:
	virtual void onAttackStart() override;

	virtual void updateAnimations() override;
};