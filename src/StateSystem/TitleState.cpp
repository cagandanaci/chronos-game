#include "TitleState.h"

TitleState::TitleState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground))
{
	const sf::Vector2f windowSize(getContext().window->getSize());

	auto titleLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "Title", GUI::LabelPreset::Title);
	titleLabel->setText("CHRONOS");
	titleLabel->centerOrigin();
	titleLabel->setPosition({ windowSize.x / 2.f, windowSize.y / 4.f });

	auto promptLabel = std::make_shared<GUI::Label>(getContext().fontManager->get(FontID::PixelOp), "Prompt");
	promptLabel->setText("Press any key to continue...");
	promptLabel->setCharacterSize(24);
	promptLabel->centerOrigin();
	promptLabel->setPosition({ windowSize.x / 2.f, windowSize.y * 3.f / 4.f });
	promptLabel->setBlinking(true);

	mGUIContainer.addToChildren(titleLabel);
	mGUIContainer.addToChildren(promptLabel);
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
	mGUIContainer.update(dt);
	return false;
}

void TitleState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
