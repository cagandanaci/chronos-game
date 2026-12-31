#include "MusicPlayer.h"

#include <cassert>

#include <SFML/Audio.hpp>

namespace
{
	MusicManager* musicManager = nullptr;
	sf::Music* currentMusic = nullptr;
}

void MusicPlayer::setMusics(MusicManager& musics)
{
	musicManager = &musics;
}

void MusicPlayer::play(MusicID id, float volume)
{
	assert(musicManager && "Musics weren't set.");

	sf::Music& music = musicManager->get(id);

	if (currentMusic != &music)
		stop();

	currentMusic = &music;
	music.setVolume(volume);
	music.setLooping(true);

	// Calling play on a music that is already playing restarts it.
	if (music.getStatus() != sf::Music::Status::Playing)
		music.play();
}

void MusicPlayer::pause()
{
	if (currentMusic)
		currentMusic->pause();
}

void MusicPlayer::resume()
{
	if (currentMusic && currentMusic->getStatus() == sf::Music::Status::Paused)
		currentMusic->play();
}

void MusicPlayer::stop()
{
	if (currentMusic)
		currentMusic->stop();

	currentMusic = nullptr;
}
