#include "MenuState.h"
#include "GUI_Button.h"
#include "GUI_Label.h"
#include "MusicPlayer.h"

#include <memory>

MenuState::MenuState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground))
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue", GUI::ButtonPreset::TextOnly);
	continueButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	continueButton->move({ 0, -64.f });
	continueButton->setSelectable(getContext().gameSave->saveProgressed);
	continueButton->setCallback([this]() {
		requestStackPop();
		requestStackPush(StateID::Game);
	});

	auto newGameButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "New Game", GUI::ButtonPreset::TextOnly);
	newGameButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	newGameButton->setCallback([this]() {
		if (getContext().gameSave->saveProgressed)
			createNewGamePopUp();
		else
			startNewGame();
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game", GUI::ButtonPreset::TextOnly);
	exitButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	exitButton->move({ 0, 64.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	mGUIContainer.addToChildren(continueButton);
	mGUIContainer.addToChildren(newGameButton);
	mGUIContainer.addToChildren(exitButton);

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "CHRONOS", GUI::LabelPreset::Title);
	titleLabel->setCharacterSize(64);
	titleLabel->setFillColor(sf::Color::Cyan);
	titleLabel->centerOrigin();
	titleLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 6.f));
	mGUIContainer.addToChildren(titleLabel);

	MusicPlayer::play(MusicID::Menu, MUSIC_VOLUME);
}

void MenuState::startNewGame()
{
	*getContext().gameSave = GameSave();
	requestStackPop();
	requestStackPush(StateID::Game);
}

void MenuState::createNewGamePopUp()
{
	mPopUp = std::make_unique<GUI::PopUp>(*getContext().textureManager, "New Game Pop-up");
	mPopUp->setPosition(getContext().window->getDefaultView().getCenter());

	auto question = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOpBold), "Start a new game?", GUI::LabelPreset::DefaultBlack);
	question->centerOrigin();
	question->setPosition({ 0.f, -70.f });

	auto warning = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOpBold), "Your save will be deleted.", GUI::LabelPreset::DefaultBlack);
	warning->centerOrigin();
	warning->setPosition({ 0.f, -30.f });

	auto noButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "No");
	noButton->setPosition({ 100.f, 55.f });
	noButton->setCallback([this]() { mPopUp->close(); });

	auto yesButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Yes");
	yesButton->setPosition({ -100.f, 55.f });
	yesButton->setCallback([this]() { startNewGame(); });

	// The first button added gets selected, so the save isn't deleted by accident.
	mPopUp->addToChildren(noButton);
	mPopUp->addToChildren(yesButton);
	mPopUp->addToChildren(question);
	mPopUp->addToChildren(warning);
}

bool MenuState::processEvents(const sf::Event& event)
{
	if (mPopUp)
		mPopUp->processEvents(event);
	else
		mGUIContainer.processEvents(event);

	return false;
}

bool MenuState::update(sf::Time dt)
{
	if (mPopUp)
	{
		mPopUp->update(dt);
		if (mPopUp->isClosed())
			mPopUp.reset();
	}
	else
		mGUIContainer.update(dt);

	return false;
}

void MenuState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
	if (mPopUp)
		window.draw(*mPopUp);
}
