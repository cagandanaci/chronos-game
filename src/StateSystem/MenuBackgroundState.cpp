#include "MenuBackgroundState.h"

#include <algorithm>

MenuBackgroundState::MenuBackgroundState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().textureManager->get(TextureID::MenuBackground))
{
	const float factor = std::max(static_cast<float>(getContext().window->getSize().x) / mBackground.getTexture().getSize().x, static_cast<float>(getContext().window->getSize().y) / mBackground.getTexture().getSize().y);
	mBackground.setScale({ factor, factor });
}

void MenuBackgroundState::draw()
{
	sf::RenderWindow& window = *getContext().window;
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
