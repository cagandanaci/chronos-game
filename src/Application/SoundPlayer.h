#pragma once

#include "ResourceManager.h"

#include <vector>

#include <SFML/System/Vector2.hpp>

// Plays sounds from anywhere. Every played sound is separate, so the same sound can overlap with itself,
// and it keeps playing even if the object that played it gets deleted.
namespace SoundPlayer
{
	// Sets where the sound buffers come from. Call it once, before any sound is played.
	void setBuffers(const SoundBufferManager& buffers);

	// Sets the location that the distance of the owned sounds is measured from. Call it once per tick.
	void setListenerPosition(const sf::Vector2f& position);

	// Sounds without an owner are for the UI, they aren't paused or stopped with the game.
	// volume is from 0 to 100. speed is a multiplier, 0.5 plays the sound at half speed and also makes it deeper.
	void play(SoundID id, float volume = 100.f, float speed = 1.f);

	// ownerID is the ID of the node the sound belongs to. position is where it's played in the world, the sound
	// gets quieter with its distance to the listener. The distance is only checked when the sound starts.
	void play(SoundID id, unsigned int ownerID, const sf::Vector2f& position, float volume = 100.f, float speed = 1.f);

	// Plays a random sound from the list. Plays nothing if the list is empty.
	void playRandom(const std::vector<SoundID>& ids, float volume = 100.f, float speed = 1.f);
	void playRandom(const std::vector<SoundID>& ids, unsigned int ownerID, const sf::Vector2f& position, float volume = 100.f, float speed = 1.f);

	// Stops every sound that belongs to the owner.
	void stop(unsigned int ownerID);

	// Pauses every sound that has an owner.
	void pauseOwned();

	// Continues the paused sounds from where they were paused.
	void resumeOwned();

	// Stops every sound that has an owner. Call it when the game ends.
	void stopOwned();

	// Removes the sounds that ended. Call it once per tick.
	void update();

	// Stops and removes every sound. Must be called before the sound buffers are destroyed.
	void clear();
}
