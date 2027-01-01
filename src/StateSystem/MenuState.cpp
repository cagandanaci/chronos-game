#include "MenuState.h"
#include "GUI_Button.h"
#include "GUI_Label.h"
#include "MusicPlayer.h"

#include <memory>

MenuState::MenuState(StateStack& stack, Context context)
	: MenuBackgroundState(stack, context)
{
	auto continueButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Continue Button", GUI::ButtonPreset::TextOnly);
	continueButton->setText("Continue");
	continueButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	continueButton->move({ 0.f, -64.f });
	continueButton->setSelectable(getContext().gameSave->saveProgressed);
	continueButton->setCallback([this]() {
		requestStackPop();
		requestStackPush(StateID::Game);
	});

	auto newGameButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "New Game Button", GUI::ButtonPreset::TextOnly);
	newGameButton->setText("New Game");
	newGameButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	newGameButton->setCallback([this]() {
		if (getContext().gameSave->saveProgressed)
			createNewGamePopUp();
		else
			startNewGame();
	});

	auto exitButton = std::make_shared<GUI::Button>(*getContext().textureManager, *getContext().fontManager, "Exit Game Button", GUI::ButtonPreset::TextOnly);
	exitButton->setText("Exit Game");
	exitButton->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 2.f));
	exitButton->move({ 0.f, 64.f });
	exitButton->setCallback([this]() {
		requestStackClear();
	});

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "Menu Title Label", GUI::LabelPreset::Title);
	titleLabel->setText("CHRONOS");
	titleLabel->setCharacterSize(64);
	titleLabel->centerOrigin();
	titleLabel->setPosition(sf::Vector2f(getContext().window->getDefaultView().getSize().x / 6.f, getContext().window->getDefaultView().getSize().y / 6.f));

	mGUIContainer.addToChildren(continueButton);
	mGUIContainer.addToChildren(newGameButton);
	mGUIContainer.addToChildren(exitButton);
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

	auto question = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOpBold), "Question", GUI::LabelPreset::DefaultBlack);
	question->setText("Start a new game?");
	question->centerOrigin();
	question->setPosition({ 0.f, -70.f });

	auto warning = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOpBold), "Warning", GUI::LabelPreset::DefaultBlack);
	warning->setText("Your save will be deleted.");
	warning->centerOrigin();
	warning->setPosition({ 0.f, -30.f });

	auto noButton = std::make_shared<GUI::Button>(*getContext().textureManager, getContext().fontManager->get(FontID::PixelOpBold), "No Button");
	noButton->setText("No");
	noButton->setPosition({ 100.f, 55.f });
	noButton->setCallback([this]() { mPopUp->close(); });

	auto yesButton = std::make_shared<GUI::Button>(*getContext().textureManager, getContext().fontManager->get(FontID::PixelOpBold), "Yes Button");
	yesButton->setText("Yes");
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
	MenuBackgroundState::draw();

	if (mPopUp)
		getContext().window->draw(*mPopUp);
}
