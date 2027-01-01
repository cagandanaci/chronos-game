#include "SoundPlayer.h"
#include "Random.h"
#include "Constants.h"

#include <algorithm>
#include <cassert>
#include <list>
#include <optional>

#include <SFML/Audio.hpp>

namespace
{
	struct OwnedSound
	{
		sf::Sound sound;
		std::optional<unsigned int> ownerID;
	};

	const SoundBufferManager* soundBuffers = nullptr;
	sf::Vector2f listenerPosition;

	// A list never moves its elements, so adding or removing a sound doesn't affect the ones that are playing.
	std::list<OwnedSound> sounds;

	void addSound(SoundID id, float volume, float speed, std::optional<unsigned int> ownerID)
	{
		assert(soundBuffers && "Sound buffers weren't set.");

		sounds.push_back({ sf::Sound(soundBuffers->get(id)), ownerID });
		sounds.back().sound.setVolume(volume);
		sounds.back().sound.setPitch(speed);
		sounds.back().sound.play();
	}

	// Returns what the volume of a sound played at the position is multiplied by, from 0 to 1.
	// 1 up to SOUND_MAX_VOLUME_DISTANCE from the listener, 0 from SOUND_ZERO_VOLUME_DISTANCE on, fades in between.
	float getDistanceMultiplier(const sf::Vector2f& position)
	{
		const float distance = (position - listenerPosition).length();
		const float fadeLength = SOUND_ZERO_VOLUME_DISTANCE - SOUND_MAX_VOLUME_DISTANCE;
		return std::clamp((SOUND_ZERO_VOLUME_DISTANCE - distance) / fadeLength, 0.f, 1.f);
	}

	SoundID getRandomID(const std::vector<SoundID>& ids)
	{
		return ids[randomInt(0, static_cast<int>(ids.size()) - 1)];
	}
}

void SoundPlayer::setBuffers(const SoundBufferManager& buffers)
{
	soundBuffers = &buffers;
}

void SoundPlayer::setListenerPosition(const sf::Vector2f& position)
{
	listenerPosition = position;
}

void SoundPlayer::play(SoundID id, float volume, float speed)
{
	addSound(id, volume, speed, std::nullopt);
}

void SoundPlayer::play(SoundID id, unsigned int ownerID, const sf::Vector2f& position, float volume, float speed)
{
	addSound(id, volume * getDistanceMultiplier(position), speed, ownerID);
}

void SoundPlayer::playRandom(const std::vector<SoundID>& ids, float volume, float speed)
{
	if (!ids.empty())
		play(getRandomID(ids), volume, speed);
}

void SoundPlayer::playRandom(const std::vector<SoundID>& ids, unsigned int ownerID, const sf::Vector2f& position, float volume, float speed)
{
	if (!ids.empty())
		play(getRandomID(ids), ownerID, position, volume, speed);
}

void SoundPlayer::stop(unsigned int ownerID)
{
	// Removing a sound also stops it.
	sounds.remove_if([ownerID](const OwnedSound& owned) {
		return owned.ownerID == ownerID;
	});
}

void SoundPlayer::pauseOwned()
{
	for (OwnedSound& owned : sounds)
	{
		if (owned.ownerID.has_value() && owned.sound.getStatus() == sf::Sound::Status::Playing)
			owned.sound.pause();
	}
}

void SoundPlayer::resumeOwned()
{
	for (OwnedSound& owned : sounds)
	{
		if (owned.ownerID.has_value() && owned.sound.getStatus() == sf::Sound::Status::Paused)
			owned.sound.play();
	}
}

void SoundPlayer::stopOwned()
{
	sounds.remove_if([](const OwnedSound& owned) {
		return owned.ownerID.has_value();
	});
}

void SoundPlayer::update()
{
	sounds.remove_if([](const OwnedSound& owned) {
		return owned.sound.getStatus() == sf::Sound::Status::Stopped;
	});
}

void SoundPlayer::clear()
{
	sounds.clear();
}
