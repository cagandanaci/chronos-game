#include "OverlayState.h"
#include "Constants.h"

OverlayState::OverlayState(StateStack& stack, Context context)
	: State(stack, context),
	mBackground(getContext().window->getDefaultView().getSize())
{
	mBackground.setFillColor(OVERLAY_BACKGROUND_COLOR);
}

void OverlayState::draw()
{
	sf::RenderWindow& window = *getContext().window;

	window.setView(window.getDefaultView());
	window.draw(mBackground);
	window.draw(mGUIContainer);
}
