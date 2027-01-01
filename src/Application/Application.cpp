#include "Application.h"
#include "TitleState.h"
#include "MenuState.h"
#include "GameState.h"
#include "PauseState.h"
#include "YouDiedState.h"
#include "Constants.h"
#include "Input.h"
#include "MusicPlayer.h"
#include "SoundPlayer.h"

#include <optional>
#include <filesystem>

Application::Application()
	: mWindow(sf::VideoMode({ WINDOW_WIDTH, WINDOW_HEIGHT }), "Chronos", sf::Style::Titlebar | sf::Style::Close),
	mStateStack(State::Context(mWindow, mTextureManager, mFontManager, mGameSave))
{
	loadTextures();
	loadFonts();
	loadSoundBuffers();
	loadMusics();
	registerStates();
	mStateStack.requestPush(StateID::Title);
}

// Loading resources

void Application::loadTextures()
{
	mTextureManager.load(TextureID::Empty, "assets/textures/empty-texture.png");
	mTextureManager.load(TextureID::BlackTexture, "assets/textures/black-texture.png");

	mTextureManager.load(TextureID::MenuBackground, "assets/textures/backgrounds/menu-background.png");

	// GUI
	mTextureManager.load(TextureID::NormalButton, "assets/textures/gui/normal-button.png");
	mTextureManager.load(TextureID::PressedButton, "assets/textures/gui/pressed-button.png");

	mTextureManager.load(TextureID::PopUpPanels, "assets/textures/gui/popup-background.png");

	mTextureManager.load(TextureID::HealthBarFrame, "assets/textures/gui/health-bar-frame.png");
	mTextureManager.load(TextureID::HealthBarInside, "assets/textures/gui/health-bar-inside.png");
	mTextureManager.load(TextureID::BossHealthBarFrame, "assets/textures/gui/boss-health-bar-frame.png");
	mTextureManager.load(TextureID::BossHealthBarInside, "assets/textures/gui/boss-health-bar-inside.png");

	mTextureManager.load(TextureID::SyringeSymbol, "assets/textures/gui/syringe-symbol.png");

	// Rooms
	mTextureManager.load(TextureID::Room1Background, "assets/textures/backgrounds/med-room1.png");
	mTextureManager.get(TextureID::Room1Background).setRepeated(true);
	mTextureManager.load(TextureID::Room1Floor, "assets/textures/backgrounds/floors/med-floor1.png");
	mTextureManager.get(TextureID::Room1Floor).setRepeated(true);
	mTextureManager.load(TextureID::Room1LeftWall, "assets/textures/backgrounds/walls/med-left-wall1.png");
	mTextureManager.load(TextureID::Room1RightWall, "assets/textures/backgrounds/walls/med-right-wall.png");
	mTextureManager.load(TextureID::Room2Background, "assets/textures/backgrounds/med-room2.png");
	mTextureManager.get(TextureID::Room2Background).setRepeated(true);
	mTextureManager.load(TextureID::Room2Floor, "assets/textures/backgrounds/floors/med-floor2.png");
	mTextureManager.get(TextureID::Room2Floor).setRepeated(true);
	mTextureManager.load(TextureID::Room2LeftWall, "assets/textures/backgrounds/walls/med-left-wall2.png");
	mTextureManager.load(TextureID::Room2RightWall, "assets/textures/backgrounds/walls/med-right-wall2.png");
	mTextureManager.load(TextureID::BackgroundFiller1, "assets/textures/backgrounds/med-filler-background1.png");
	mTextureManager.get(TextureID::BackgroundFiller1).setRepeated(true);
	mTextureManager.load(TextureID::RoomPlatform, "assets/textures/platforms/64x6-platform.png");

	// Pawns
	mTextureManager.load(TextureID::Player, "assets/textures/sheets/player-sheet.png");
	mTextureManager.load(TextureID::Knight, "assets/textures/sheets/knight-sheet.png");
	mTextureManager.load(TextureID::Minotaur, "assets/textures/sheets/minotaur-sheet.png");
	mTextureManager.load(TextureID::Wizard, "assets/textures/sheets/wizard-sheet.png");
	mTextureManager.load(TextureID::Robot, "assets/textures/sheets/robot-sheet.png");
	mTextureManager.load(TextureID::BossRobot, "assets/textures/sheets/boss-robot-sheet.png");

	// Projectiles
	mTextureManager.load(TextureID::Fireball, "assets/textures/projectiles/fireball-sheet.png");
	mTextureManager.load(TextureID::RobotBullet, "assets/textures/projectiles/robot-bullet.png");

	mTextureManager.load(TextureID::DeathRayStart, "assets/textures/projectiles/death-ray-start.png");
	mTextureManager.load(TextureID::DeathRay, "assets/textures/projectiles/death-ray.png");

	mTextureManager.load(TextureID::Spikes, "assets/textures/platforms/spikes.png");

	mTextureManager.load(TextureID::Teleporter, std::filesystem::exists("assets/textures/teleporter.png")
		? "assets/textures/teleporter.png" : "assets/textures/teleportation.png");

	// Upgrades
	mTextureManager.load(TextureID::TempUpgrade, "assets/textures/upgrades/temp-upgrade.png");
	mTextureManager.load(TextureID::HealersWill, "assets/textures/upgrades/healers-will.png");
	mTextureManager.load(TextureID::ShieldOfAtlas, "assets/textures/upgrades/shield-of-atlas.png");
	mTextureManager.load(TextureID::LaserSword, "assets/textures/upgrades/laser-sword.png");
}
void Application::loadFonts()
{
	mFontManager.load(FontID::PixelOp, "assets/fonts/pixel-operator.ttf");
	mFontManager.get(FontID::PixelOp).setSmooth(false);
	mFontManager.load(FontID::PixelOpBold, "assets/fonts/pixel-operator-bold.ttf");
	mFontManager.get(FontID::PixelOpBold).setSmooth(false);
}

void Application::loadSoundBuffers()
{
	// UI
	mSoundBufferManager.load(SoundID::Confirm, "assets/sounds/ui/confirm.wav");
	mSoundBufferManager.load(SoundID::Cancel, "assets/sounds/ui/cancel.wav");

	// Combat
	mSoundBufferManager.load(SoundID::SwordAttack1, "assets/sounds/combat/sword/attack1.wav");
	mSoundBufferManager.load(SoundID::SwordAttack2, "assets/sounds/combat/sword/attack2.wav");
	mSoundBufferManager.load(SoundID::SwordHit1, "assets/sounds/combat/sword/hit1.wav");
	mSoundBufferManager.load(SoundID::SwordHit2, "assets/sounds/combat/sword/hit2.wav");
	mSoundBufferManager.load(SoundID::SwordHit3, "assets/sounds/combat/sword/hit3.wav");
	mSoundBufferManager.load(SoundID::HeavySwordAttack, "assets/sounds/combat/heavy-sword/attack.wav");
	mSoundBufferManager.load(SoundID::MetalBlock1, "assets/sounds/combat/shield-blocks/blocked-metal1.wav");
	mSoundBufferManager.load(SoundID::MetalBlock2, "assets/sounds/combat/shield-blocks/blocked-metal2.wav");
	mSoundBufferManager.load(SoundID::MetalBlock3, "assets/sounds/combat/shield-blocks/blocked-metal3.wav");
	mSoundBufferManager.load(SoundID::FireballShoot, "assets/sounds/combat/fireball/shoot.wav");
	mSoundBufferManager.load(SoundID::FireballHit, "assets/sounds/combat/fireball/hit.wav");
	mSoundBufferManager.load(SoundID::DeathRay, "assets/sounds/combat/boss1/death-ray.wav");
	mSoundBufferManager.load(SoundID::DeathRayHit, "assets/sounds/combat/boss1/death-ray-hit.wav");

	// Pickups
	mSoundBufferManager.load(SoundID::Pickup1, "assets/sounds/pickups/pickup1.wav");

	mSoundBufferManager.load(SoundID::Death, "assets/sounds/death.wav");

	SoundPlayer::setBuffers(mSoundBufferManager);
}

void Application::loadMusics()
{
	mMusicManager.load(MusicID::Menu, "assets/musics/menu.ogg");
	mMusicManager.load(MusicID::Level1, "assets/musics/level1.ogg");
	mMusicManager.load(MusicID::Level2, "assets/musics/level2.ogg");

	MusicPlayer::setMusics(mMusicManager);
}

void Application::registerStates()
{
	// Register every newly added state here.
	mStateStack.registerState<TitleState>(StateID::Title);
	mStateStack.registerState<MenuState>(StateID::MainMenu);
	mStateStack.registerState<GameState>(StateID::Game);
	mStateStack.registerState<PauseState>(StateID::Pause);
	mStateStack.registerState<YouDiedState>(StateID::YouDied);
}

void Application::run()
{
	sf::Clock clock;
	auto timeSinceLastUpdate = sf::Time::Zero;

	// Applies the stack actions requested before the game loop. The first tick may have 
	// no events and no update, so mStateStack would still be empty and the application 
	// would close.
	update(TIME_PER_FRAME);
	do
	{
		processEvents();

		// Fixed time steps
		timeSinceLastUpdate += clock.restart();

		while (timeSinceLastUpdate > TIME_PER_FRAME)
		{
			timeSinceLastUpdate -= TIME_PER_FRAME;
			processEvents();
			update(TIME_PER_FRAME);
		}

		draw();

	} while (mWindow.isOpen() && !mStateStack.isEmpty());

	SoundPlayer::clear();
}

void Application::processEvents()
{
	while (const std::optional event = mWindow.pollEvent())
	{
		if (event->is<sf::Event::Closed>())
			mWindow.close();

		Input::processEvents(*event);
		mStateStack.processEvents(*event);
	}
}

void Application::update(sf::Time dt)
{
	mStateStack.update(dt);
	SoundPlayer::update();

	// Needs to run last, so isJustPressed compares this tick with the last one.
	Input::update(mWindow);
}

void Application::draw()
{
	mWindow.clear(sf::Color::Black);

	mStateStack.draw();

	mWindow.display();
}
