#include "GUI_Bar.h"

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

sf::Vector2f GUI::Bar::getPosition() const
{
	return mFrameSprite.getPosition();
}

sf::Vector2f GUI::Bar::getScale() const
{
	return mFrameSprite.getScale();
}

sf::Vector2f GUI::Bar::getInsideOffset() const
{
	return mInsideOffset;
}

void GUI::Bar::setPosition(sf::Vector2f position)
{
	mFrameSprite.setPosition(position);
	mInsideSprite.setPosition(position);
}

void GUI::Bar::setScale(sf::Vector2f scale)
{
	mFrameSprite.setScale(scale);
	mInsideSprite.setScale(scale);
}

void GUI::Bar::setInsideOffset(sf::Vector2f offset) 
{
	mInsideOffset = offset;
}

void GUI::Bar::processEvents(const std::optional<sf::Event> event)
{
}

void GUI::Bar::update(sf::Time dt)
{
	mRatio = mGetBoundVariable() / mMaxBoundVariable;

	sf::IntRect textureRect = mTextureRect;
	textureRect.size.x = mTextureRect.size.x * mRatio;

	mInsideSprite.setTextureRect(textureRect);
	sf::Vector2f offset{ mInsideOffset.x * mFrameSprite.getScale().x, mInsideOffset.y * mFrameSprite.getScale().y };
	mInsideSprite.setPosition(mFrameSprite.getPosition() + offset);
}

void GUI::Bar::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mFrameSprite, states);
	target.draw(mInsideSprite, states);
}
