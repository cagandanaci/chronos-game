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

class Wizard : public Enemy
{
public:
	Wizard(
		const sf::Texture& texture,
		const Player* player,
		ProjectileData projectileData,
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Wizard() = default;

	enum class AnimID
	{
		Idle,
		Walk,
		Attack1,
		Attack2,
		Shoot,
		Attack3,
		Hurt,
		Dead,

		TempShield
	};

private:
	virtual void onFireStart() override;
	
	virtual void onAttackStart() override;

	// Always picks attack 3 when the player is in its distance range, and a random attack otherwise.
	virtual int chooseAttackVariant() const override;

	virtual void updateCurrent(sf::Time dt) override;

	virtual void updateAnimations() override;
};
