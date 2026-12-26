#pragma once

#include "Enemy.h"

/*
*===============================================================
*					BOSS ABSTRACT CLASS
*===============================================================
*/

// The base class of the bosses. Everything all bosses share goes here.
class Boss : public Enemy
{
public:
	Boss(
		const sf::Texture& texture,
		const Player* player,
		sf::Vector2i frameSize,
		sf::FloatRect hitbox,
		sf::Vector2f zoneOrigin,
		float maxHealth,
		ProjectileData projectileData = {},
		const std::string& name = DEFAULT_STRING.data()
	);
	virtual ~Boss() = default;

	virtual bool isBoss() const override;

	using Enemy::getCollisionTypeWith;
	// Bosses pass through platforms, so they can only stand on the floor of the room.
	virtual CollisionType getCollisionTypeWith(CollisionGroup otherGroup) const override;

	// Can be used for multiple phase boss fights, it was not used in the scope of the current project.
	int phase = 1;

	// True if the boss has entered the view. Boss shouldn't do anything if this is false.
	bool enteredView = false;
	// The time the boss waits after it enters the view, before it starts acting.
	sf::Time entranceDelay = DEFAULT_BOSS_ENTRANCE_DELAY;

protected:
	// Also counts the time since the boss entered the view.
	virtual void updateTimers(sf::Time dt) override;

	// Does nothing until the boss has entered the view and the entrance delay is over.
	virtual void handleActions() override;

private:
	// Counts up once the boss has entered the view, until it reaches entranceDelay.
	sf::Time mEntranceTimer = sf::Time::Zero;
};
