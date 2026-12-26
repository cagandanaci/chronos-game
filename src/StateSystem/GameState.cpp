#include "GameState.h"

#include <memory>
#include <string>

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *getContext().textureManager)
{
	auto healthBar = std::make_shared<GUI::Bar>(
		*getContext().textureManager,
		[this]() { return mWorld.getPlayerHealth(); },
		mWorld.getPlayerMaxHealth(),
		"Player Health Bar"
	);
	healthBar->setPosition({ 20.f, 20.f });
	healthBar->setScale({ 2.f, 2.f });

	auto bossHealthBar = std::make_shared<GUI::Bar>(
		getContext().textureManager->get(TextureID::BossHealthBarFrame),
		getContext().textureManager->get(TextureID::BossHealthBarInside),
		[this]() { if (mWorld.hasBoss()) return mWorld.getBossHealth(); else return 0.f; },
		mWorld.getBossMaxHealth(),
		"Boss Health Bar"
	);
	bossHealthBar->visible = false;
	bossHealthBar->setText(getContext().fontManager->get(FontID::PixelOp), "Alpha-728");
	bossHealthBar->centerOrigin();
	bossHealthBar->setPosition({ getContext().window->getDefaultView().getCenter().x, getContext().window->getDefaultView().getSize().y * 0.925f});
	bossHealthBar->setScale({ 2.f, 2.f });
	mBossBar = bossHealthBar.get();

	auto healCount = std::make_shared<GUI::BoundLabel>(
		getContext().fontManager->get(FontID::PixelOp),
		[this]() { return std::to_string(mWorld.getPlayerHealCount()); },
		"Player Heal Count"
	);
	healCount->setPosition({ 60.f, 40.f });
	healCount->setCharacterSize(24.f);

	auto syringe = std::make_shared<GUI::Image>(
		getContext().textureManager->get(TextureID::SyringeSymbol),
		"Syringe Symbol"
	);
	syringe->setPosition({ 25.f, 45.f });
	syringe->setScale({ 1.5f, 1.5f });
	
	mGUI_Container.addToChildren(healthBar);
	mGUI_Container.addToChildren(bossHealthBar);
	mGUI_Container.addToChildren(healCount);
	mGUI_Container.addToChildren(syringe);

	std::string text = "Press A-D to move left or right\nPress Space for jump.\nPress LMB for attack.\nPress C to heal\nPress CTRL to slide";
	auto debugText = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), text);
	debugText->setCharacterSize(16);
//	mGUI_Container.addToChildren(debugText);
}

void GameState::checkForBoss()
{
	mBossBar->visible = mWorld.hasBossEnteredView();
}

bool GameState::processEvents(const sf::Event& event)
{
	if (event.is<sf::Event::FocusLost>())
		requestStackPush(StateID::Pause);

	else if (const auto keyPressed = event.getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
		{
			requestStackPush(StateID::Pause);
		}
	}

	mWorld.processEvents(event);
	return false;
}

bool GameState::update(sf::Time dt)
{
	mWorld.update(dt);
	checkForBoss();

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
			mYouDiedPushed = true;
		}
	}

	return false;
}

void GameState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	mWorld.render();
	window.setView(window.getDefaultView());
	window.draw(mGUI_Container);
}
