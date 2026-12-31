#pragma once

#include "ResourceManager.h"

// Plays music from anywhere. Only one music plays at a time, and it loops until it's stopped or replaced.
namespace MusicPlayer
{
	// Sets where the musics come from. Call it once, before any music is played.
	void setMusics(MusicManager& musics);

	// Replaces the current music. If the same music is already playing, it continues without restarting.
	// volume is from 0 to 100.
	void play(MusicID id, float volume = 100.f);

	void pause();

	// Continues the paused music from where it was paused.
	void resume();

	// The music starts from the beginning the next time it's played.
	void stop();
}
