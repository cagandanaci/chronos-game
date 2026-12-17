#include "GUI_Bar.h"

#include <algorithm>

bool GUI::Bar::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::Bar::getCollisionBounds() const
{
	return std::nullopt;
}

float GUI::Bar::getBoundVariable() const
{
	return mGetBoundVariable();
}

sf::Vector2f GUI::Bar::getInsideOffset() const
{
	return mInsideOffset;
}

void GUI::Bar::setInsideOffset(sf::Vector2f offset) 
{
	mInsideOffset = offset;
	mInsideSprite.setPosition(mFrameSprite.getPosition() + offset);
}

void GUI::Bar::processEvents(const sf::Event& event)
{
}

void GUI::Bar::update(sf::Time dt)
{
	mRatio = mGetBoundVariable() / mMaxBoundVariable;
	mRatio = std::clamp(mRatio, 0.f, 1.f);

	sf::IntRect textureRect = mTextureRect;
	textureRect.size.x = static_cast<int>(mTextureRect.size.x * mRatio);

	mInsideSprite.setTextureRect(textureRect);
}

void GUI::Bar::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(mFrameSprite, states);
	target.draw(mInsideSprite, states);
}
