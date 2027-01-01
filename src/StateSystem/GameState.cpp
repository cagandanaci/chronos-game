#include "GameState.h"
#include "GUI_PermUpgradeList.h"
#include "GUI_TempUpgradeList.h"
#include "Input.h"
#include "MusicPlayer.h"
#include "SoundPlayer.h"

#include <memory>
#include <string>

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *getContext().textureManager, *getContext().gameSave)
{
	auto healthBar = std::make_shared<GUI::Bar>(
		*getContext().textureManager,
		[this]() { return mWorld.getPlayerHealth() / mWorld.getPlayerMaxHealth(); },
		"Player Health Bar"
	);
	healthBar->setPosition({ 20.f, 20.f });
	healthBar->setScale({ 2.5f, 2.5f });

	auto bossHealthBar = std::make_shared<GUI::Bar>(
		getContext().textureManager->get(TextureID::BossHealthBarFrame),
		getContext().textureManager->get(TextureID::BossHealthBarInside),
		[this]() { return mWorld.hasBoss() ? mWorld.getBossHealth() / mWorld.getBossMaxHealth() : 0.f; },
		"Boss Health Bar"
	);
	bossHealthBar->visible = false;
	bossHealthBar->setText(getContext().fontManager->get(FontID::PixelOp), "Alpha-728");
	bossHealthBar->centerOrigin();
	bossHealthBar->setPosition({ getContext().window->getDefaultView().getCenter().x, getContext().window->getDefaultView().getSize().y * 0.925f });
	bossHealthBar->setScale({ 2.f, 2.f });
	mBossBar = bossHealthBar.get();

	auto healCount = std::make_shared<GUI::BoundLabel>(
		getContext().fontManager->get(FontID::PixelOp),
		[this]() { return std::to_string(mWorld.getPlayerHealCount()); },
		"Player Heal Count"
	);
	healCount->setPosition({ 60.f, 42.f });
	healCount->setCharacterSize(32.f);

	auto syringe = std::make_shared<GUI::Image>(
		getContext().textureManager->get(TextureID::SyringeSymbol),
		"Syringe Symbol"
	);
	syringe->setPosition({ 25.f, 50.f });
	syringe->setScale({ 1.8f, 1.8f });

	auto permUpgrades = std::make_shared<GUI::PermUpgradeList>(
		*getContext().textureManager,
		[this]() { return mWorld.getPlayerPermUpgrades(); },
		"Permanent Upgrades"
	);
	permUpgrades->setPosition({ 90.f, 48.f });

	auto tempUpgrades = std::make_shared<GUI::TempUpgradeList>(
		getContext().fontManager->get(FontID::PixelOp),
		[this]() { return mWorld.getPlayerTempUpgrades(); },
		"Temporary Upgrades"
	);
	tempUpgrades->setPosition({ 25.f, 84.f });

	auto roomClearedLabel = std::make_shared<GUI::Label>(
		getContext().fontManager->get(FontID::PixelOp),
		"Room cleared! Teleporter is to the right"
	);
	roomClearedLabel->setCharacterSize(24);
	roomClearedLabel->centerOrigin();
	roomClearedLabel->setPosition({ getContext().window->getDefaultView().getCenter().x, 64.f });
	roomClearedLabel->setTransparent();
	mRoomClearedLabel = roomClearedLabel.get();

	mGUI_Container.addToChildren(healthBar);
	mGUI_Container.addToChildren(bossHealthBar);
	mGUI_Container.addToChildren(healCount);
	mGUI_Container.addToChildren(syringe);
	mGUI_Container.addToChildren(permUpgrades);
	mGUI_Container.addToChildren(tempUpgrades);
	mGUI_Container.addToChildren(roomClearedLabel);

	std::string text = "Press A-D to move left or right\nPress Space for jump.\nPress LMB for attack.\nPress C to heal\nPress CTRL to slide";
	auto debugText = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), text);
	debugText->setCharacterSize(16);
	//	mGUI_Container.addToChildren(debugText);

	MusicPlayer::play(MusicID::Level1, MUSIC_VOLUME);
}

GameState::~GameState()
{
	SoundPlayer::stopOwned();
	MusicPlayer::stop();
}

void GameState::pauseGame()
{
	requestStackPush(StateID::Pause);
	SoundPlayer::pauseOwned();
	MusicPlayer::pause();
}

void GameState::checkForBoss()
{
	mBossBar->visible = mWorld.hasBossEnteredView();
}

bool GameState::processEvents(const sf::Event& event)
{
	if (mWorld.levelComplete())
	{
		if (const auto* key = event.getIf<sf::Event::KeyPressed>();
			key && key->code == sf::Keyboard::Key::Enter)
		{
			requestStackClear();
			requestStackPush(StateID::MainMenu);
		}
		return false;
	}

	if (event.is<sf::Event::FocusLost>() || event.is<sf::Event::JoystickDisconnected>())
		pauseGame();

	mWorld.processEvents(event);
	return false;
}

bool GameState::update(sf::Time dt)
{
	// This state isn't updated while the pause menu is open, so the game isn't paused anymore.
	SoundPlayer::resumeOwned();
	MusicPlayer::resume();

	if (mWorld.levelComplete())
		return false;

	mWorld.update(dt);
	checkForBoss();

	if (mWorld.isRoomCleared() && !mWorld.levelComplete())
		mRoomClearedLabel->setOpaque();
	else
		mRoomClearedLabel->setTransparent();

	// Needs to run after checkForBoss, which shows the bar even if the boss is dead.
	if (mWorld.hasBoss() && !mWorld.isBossAlive())
	{
		mBossDeathTimer += dt;
		if (mBossDeathTimer >= BOSS_BAR_INVISIBLE_DELAY)
			mBossBar->visible = false;
	}
	else
		mBossDeathTimer = sf::Time::Zero;

	mGUI_Container.update(dt);

	if (mWorld.isPlayerDeathFinished() && !mYouDiedPushed)
	{
		mDeathTimer += dt;
		if (mDeathTimer >= YOU_DIED_SCREEN_DELAY)
		{
			requestStackPush(StateID::YouDied);
			MusicPlayer::pause();
			mYouDiedPushed = true;
		}
	}

	// Needs to run last, so the sounds that started in this tick are paused too.
	if (Input::isJustPressed(Input::ID::Pause))
		pauseGame();

	return false;
}

void GameState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	mWorld.render();
	window.setView(window.getDefaultView());
	window.draw(mGUI_Container);
	if (mWorld.levelComplete())
	{
		const auto view = window.getDefaultView();
		sf::RectangleShape shade(view.getSize());
		shade.setFillColor(sf::Color(0, 0, 0, 175));
		window.draw(shade);
		sf::Text message(getContext().fontManager->get(FontID::PixelOp),
			"Level complete!\n+1 permanent upgrade slot\nPress Enter for main menu", 32);
		message.setOrigin(message.getLocalBounds().getCenter());
		message.setPosition(view.getCenter());
		window.draw(message);
	}
}
