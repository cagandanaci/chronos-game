#pragma once

#include "Enemy.h"

#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						MINOTAUR CLASS
*===============================================================
*/

class Minotaur : public Enemy
{
public:
	Minotaur(
		const sf::Texture& texture,
		const Player* player,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Minotaur() = default;
	enum class AnimID
	{
		Idle,
		Walk,
		Attack,
		Hurt,
		Dead,
	};

private:
	virtual void onAttackStart() override;

	virtual void updateAnimations() override;
};