#include "TitleState.h"

TitleState::TitleState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground)),
	mPromptLabel(std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "Press any key to continue..."))
{
	const sf::Vector2f windowSize(getContext().window->getSize());

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "CHRONOS");
	titleLabel->setCharacterSize(96);
	titleLabel->setFillColor(sf::Color(190, 0, 0));
	titleLabel->setOutlineColor(sf::Color::Black);
	titleLabel->setOutlineThickness(2.f);
	titleLabel->centerOrigin();
	titleLabel->setPosition({ windowSize.x / 2.f, windowSize.y / 4.f });

	mPromptLabel->setCharacterSize(28);
	mPromptLabel->setFillColor(sf::Color::White);
	mPromptLabel->setOutlineColor(sf::Color::Black);
	mPromptLabel->setOutlineThickness(1.f);
	mPromptLabel->centerOrigin();
	mPromptLabel->setPosition({ windowSize.x / 2.f, windowSize.y * 3.f / 4.f });
	mPromptLabel->setBlinking(true);

	mGUIContainer.addToChildren(titleLabel);
	mGUIContainer.addToChildren(mPromptLabel);
}

bool TitleState::processEvents(const std::optional<sf::Event> event)
{
	if (event->is<sf::Event::Closed>())
		getContext().window->close();
	else if (event->is<sf::Event::KeyPressed>() || event->is<sf::Event::MouseButtonReleased>())
	{
		requestStackPop();
		requestStackPush(StateID::MainMenu);
	}

	return false;
}

bool TitleState::update(sf::Time dt)
{
	mPromptLabel->update(dt);
	return false;
}

void TitleState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
