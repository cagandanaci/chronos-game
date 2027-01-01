#pragma once

#include "StateStack.h"
#include "GameSave.h"

#include <SFML/Graphics.hpp>

/*
*=============================================================== 
*						APPLICATION CLASS
*===============================================================
*/

class Application
{
public:
	Application();

	void loadTextures();
	void loadFonts();
	void loadSoundBuffers();
	void loadMusics();
	void registerStates();
	
	void run();
	void processEvents();
	void update(sf::Time dt);
	void draw();

private:

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	sf::RenderWindow mWindow;
	TextureManager mTextureManager;
	FontManager mFontManager;
	SoundBufferManager mSoundBufferManager;
	MusicManager mMusicManager;

	StateStack mStateStack;

	GameSave mGameSave;
};