#include "State.h"
#include "StateStack.h"

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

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
	mTitle.setOrigin(snapToPixel(mTitle.getLocalBounds().position + mTitle.getLocalBounds().size / 2.f));
	mTitle.setPosition(snapToPixel({ windowSize.x / 2.f, windowSize.y / 4.f }));

	// Flashing Text
	mPromptText.setString("Press any key to continue...");
	mPromptText.setCharacterSize(28);
	mPromptText.setFillColor(sf::Color::White);
	mPromptText.setOutlineColor(sf::Color::Black);
	mPromptText.setOutlineThickness(1.f);
	mPromptText.setOrigin(snapToPixel(mPromptText.getLocalBounds().position + mPromptText.getLocalBounds().size / 2.f));
	mPromptText.setPosition(snapToPixel({ windowSize.x / 2.f, windowSize.y * 3.f / 4.f }));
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
	mTitle(getContext().fontManager->get(FontID::PixelOp))
{
	// Start Button
	auto startButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Start Game");
	startButton->setSpriteScale({ 3.5f, 3.f });
	startButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	startButton->move({ 20, -32.f });
	startButton->setTextColor(sf::Color::Black);
	startButton->setTextOffset({ 0.f, -2.5f });
	startButton->setTextOutlineThickness(0.2f);
	startButton->setCallback(
		[this]() {
			requestStackPop();
			requestStackPush(StateID::Game);
		}
	);

	// Exit Button
	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setSpriteScale({ 3.5f, 3.f });
	exitButton->setTextColor(sf::Color::Black);
	exitButton->setPosition(sf::Vector2f(getContext().window->getSize().x * 6.f / 8.f, getContext().window->getSize().y / 2.f));
	exitButton->move({ 20, 32.f });
	exitButton->setTextOffset({ 0.f, -2.5f });
	exitButton->setTextOutlineThickness(0.2f);
	exitButton->setCallback(
		[this]() {
			requestStackClear();
		}
	);

	mGUI_Container.addToChildren(startButton);
	mGUI_Container.addToChildren(exitButton);

	// Title
	mTitle.setCharacterSize(64);
	mTitle.setString("CHRONOS");
	mTitle.setFillColor(sf::Color(190,0,0));
	mTitle.setOutlineColor(sf::Color::Black);
	mTitle.setOutlineThickness(2.f);
	mTitle.setOrigin(snapToPixel(mTitle.getLocalBounds().position + mTitle.getGlobalBounds().size / 2.f));
	mTitle.setPosition(snapToPixel(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 6.f)));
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
	mGUI_Container.updateHover(sf::Mouse::getPosition(*getContext().window));
	return false;
}

void MenuState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	
	window.draw(mBackground);

	window.draw(mGUI_Container);

	window.draw(mTitle);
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
	// Continue Button
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue ");
	continueButton->setSpriteScale({ 3.5f, 3.f });
	continueButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	continueButton->move({ 0, -64.f });
	continueButton->setTextColor(sf::Color::Black);
	continueButton->setTextOffset({ 0.f, -2.5f });
	continueButton->setTextOutlineThickness(0.2f);
	continueButton->setCallback(
		[this]() {
			requestStackPop();
		}
	);

	// Main Menu Button
	auto mainMenuButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Main Menu");
	mainMenuButton->setSpriteScale({ 3.5f, 3.f });
	mainMenuButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	mainMenuButton->setTextColor(sf::Color::Black);
	mainMenuButton->setTextOffset({ 0.f, -2.5f });
	mainMenuButton->setTextOutlineThickness(0.2f);
	mainMenuButton->setCallback(
		[this]() {
			requestStackClear();
			requestStackPush(StateID::MainMenu);
		}
	);

	// Exit Button
	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game");
	exitButton->setSpriteScale({ 3.5f, 3.f });
	exitButton->setPosition(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 2.f));
	exitButton->move({ 0, 64.f });
	exitButton->setTextColor(sf::Color::Black);
	exitButton->setTextOffset({ 0.f, -2.5f });
	exitButton->setTextOutlineThickness(0.2f);
	exitButton->setCallback(
		[this]() {
			requestStackClear();
		}
	);

	mGUI_Container.addToChildren(continueButton);
	mGUI_Container.addToChildren(mainMenuButton);
	mGUI_Container.addToChildren(exitButton);

	// Pause Background
	mBackground.setFillColor(sf::Color(0, 0, 0, 80));
	mBackground.setSize(BOUNDS_SIZE);

	// Pause Text
	mText.setCharacterSize(80);
	mText.setFillColor(sf::Color::Black);
	mText.setString("PAUSE");
	mText.setOrigin(snapToPixel(mText.getLocalBounds().position + mText.getLocalBounds().size / 2.f));
	mText.setPosition(snapToPixel(sf::Vector2f(getContext().window->getSize().x / 2.f, getContext().window->getSize().y / 4.f)));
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

	mGUI_Container.processEvents(event);

	return false;
}

bool PauseState::update(sf::Time dt)
{
	mGUI_Container.updateHover(sf::Mouse::getPosition(*getContext().window));
	return false;
}

void PauseState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUI_Container);
	window.draw(mText);
}

