#include "State.h"
#include "StateStack.h"

State::Context::Context(sf::RenderWindow& window, TextureManager& textureManager, FontManager& fontManager)
	: window(&window), textureManager(&textureManager), fontManager(&fontManager)
{}

State::State(StateStack& stack, Context context)
	: mStack(stack), mContext(context)
{}

void State::requestStackAction(StackAction action, StateID id)
{
	mStack.requestAction(action, id);
}

void State::requestStackPush(StateID id)
{
	mStack.requestPush(id);
}

void State::requestStackPop()
{
	mStack.requestPop();
}

void State::requestStackClear()
{
	mStack.requestClear();
}

State::Context State::getContext() const
{
	return mContext;
}

// TITLE STATE

TitleState::TitleState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground)),
	mTitle(getContext().fontManager->get(FontID::PixelOp)),
	mPromptText(getContext().fontManager->get(FontID::PixelOp)),
	mEffectTime(sf::Time::Zero)
{
	const sf::Vector2f windowSize(getContext().window->getSize());

	// Title
	mTitle.setString("CHRONOS");
	mTitle.setCharacterSize(96);
	mTitle.setFillColor(sf::Color(190, 0, 0));
	mTitle.setOutlineColor(sf::Color::Black);
	mTitle.setOutlineThickness(2.f);
	mTitle.setOrigin(mTitle.getLocalBounds().position + mTitle.getLocalBounds().size / 2.f);
	mTitle.setPosition({ windowSize.x / 2.f, windowSize.y / 4.f });

	// Flashing Text
	mPromptText.setString("Press any key to continue...");
	mPromptText.setCharacterSize(28);
	mPromptText.setFillColor(sf::Color::White);
	mPromptText.setOutlineColor(sf::Color::Black);
	mPromptText.setOutlineThickness(1.f);
	mPromptText.setOrigin(mPromptText.getLocalBounds().position + mPromptText.getLocalBounds().size / 2.f);
	mPromptText.setPosition({ windowSize.x / 2.f, windowSize.y * 3.f / 4.f });
}

bool TitleState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

	else if (event->is<sf::Event::KeyPressed>() ||
		event->is<sf::Event::MouseButtonReleased>())
	{
		requestStackPop();
		requestStackPush(StateID::MainMenu);
	}

	return false;
}

bool TitleState::update(sf::Time dt)
{
	mEffectTime += dt;	

	// 0 -> 1 -> 0 like a wave
	const float t = (1.f - std::cos(2.f * PI * mEffectTime.asSeconds() / FADE_PERIOD)) / 2.f;
	const auto alpha = static_cast<std::uint8_t>(t * 255.f);

	sf::Color fill = mPromptText.getFillColor();
	fill.a = alpha;
	mPromptText.setFillColor(fill);

	sf::Color outline = mPromptText.getOutlineColor();
	outline.a = alpha;
	mPromptText.setOutlineColor(outline);

	return false;
}

void TitleState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	window.draw(mBackground);
	window.draw(mTitle);
	window.draw(mPromptText);
}

// MAIN MENU STATE

MenuState::MenuState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground)),
	mTitle(getContext().fontManager->get(FontID::PixelOp)),
	mStartText(getContext().fontManager->get(FontID::PixelOp)),
	mExitText(getContext().fontManager->get(FontID::PixelOp))
{
	auto startButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Start Game");
	startButton->getSprite().setScale({ 1.5f, 0.85f });
	startButton->getText().setFillColor(sf::Color::Black);
	startButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	startButton->setCallback(
		[this]() {
			requestStackPush(StateID::Game);
		}
	);

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->getSprite().setScale({ 1.5f, 0.85f });
	exitButton->getText().setFillColor(sf::Color::Black);
	exitButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	exitButton->setCallback(
		[this]() {
			requestStackClear();
		}
	);

	startButton->move({ 20, -54.f });
	exitButton->move({ 20, 54.f });

	mGUI_Container.addToChildren(startButton);
	mGUI_Container.addToChildren(exitButton);

	mTitle.setCharacterSize(64);
	mTitle.setString("CHRONOS");
	mTitle.setFillColor(sf::Color(190,0,0));
	mTitle.setOutlineColor(sf::Color::Black);
	mTitle.setOutlineThickness(1.f);
	mTitle.setOrigin(mTitle.getLocalBounds().position + mTitle.getGlobalBounds().size / 2.f);
	mTitle.setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 6.f));
}

bool MenuState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

	mGUI_Container.processEvents(event);

	return false;
}

bool MenuState::update(sf::Time dt)
{
	return false;
}

void MenuState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	
	window.draw(mBackground);

	window.draw(mGUI_Container);

	window.draw(mTitle);
	window.draw(mStartText);
	window.draw(mExitText);
}

// GAME STATE

GameState::GameState(StateStack& stack, Context context)
	: State(stack, context), mWorld(*context.window, *context.textureManager)
{}

bool GameState::processEvents(const std::optional<sf::Event> event)
{
	if(event->is<sf::Event::Closed>())
		getContext().window->close();

	else if (const auto keyPressed = event->getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
		{
			requestStackPush(StateID::Pause);
			return false;
		}
	}

	return false;
}

bool GameState::update(sf::Time dt)
{
	mWorld.update(dt);

	return false;
}

void GameState::draw()
{
	mWorld.render();
}

// PAUSE STATE

PauseState::PauseState(StateStack& stack, Context context)
	: State(stack, context), mText(getContext().fontManager->get(FontID::PixelOp))
{
	mFilter.setFillColor(sf::Color(0, 0, 0, 80));
	mFilter.setSize(BOUNDS_SIZE);

	mText.setCharacterSize(80);
	mText.setFillColor(sf::Color::Black);
	mText.setString("PAUSE");
	mText.setOrigin(mText.getLocalBounds().position + mText.getLocalBounds().size / 2.f);
	mText.setPosition(sf::Vector2f(context.window->getSize()) / 2.f);
}

bool PauseState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();

	else if (const auto keyPressed = event->getIf<sf::Event::KeyPressed>())
	{
		if (keyPressed->scancode == sf::Keyboard::Scan::Escape)
		{
			requestStackPop();
			return false;
		}
	}

	return false;
}

bool PauseState::update(sf::Time dt)
{
	return false;
}

void PauseState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	window.setView(window.getDefaultView());
	window.draw(mFilter);
	window.draw(mText);
}

