#pragma once

#include "Enemy.h"
#include "Constants.h"

#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						ROBOT CLASS
*===============================================================
*/

class Robot : public Enemy
{
public:
	Robot(
		const sf::Texture& texture,
		const Player* player,
		ProjectileData projectileData,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Robot() = default;

	enum class AnimID
	{
		Idle,
		Walk,
		Shoot1,
		Shoot2,
		Hurt,
		Dead,
		DeathRay,
		ShieldRaise,
		ShieldUp
	};

private:
	virtual void onFireStart() override;

	virtual void updateAnimations() override;
};