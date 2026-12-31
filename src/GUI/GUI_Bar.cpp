#include "GUI_Bar.h"

#include <algorithm>
#include <cmath>

GUI::Bar::Bar(const sf::Texture& frameTexture, const sf::Texture& insideTexture, const std::function<float()>& ratioGetter, const std::string& name)
	: Component(name),
	mFrameSprite(frameTexture), mInsideSprite(insideTexture),
	mGetRatio(ratioGetter)
{
	mInsideSprite.setPosition(mFrameSprite.getPosition() + mInsideOffset);
}

GUI::Bar::Bar(const TextureManager& textureManager, const std::function<float()>& ratioGetter, const std::string& name)
	: Bar(textureManager.get(TextureID::HealthBarFrame), textureManager.get(TextureID::HealthBarInside), ratioGetter, name)
{
}

bool GUI::Bar::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::Bar::getCollisionBounds() const
{
	return std::nullopt;
}

float GUI::Bar::getRatio() const
{
	return mRatio;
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

void GUI::Bar::setText(const sf::Font& font, const std::string& text, unsigned characterSize)
{
	mText.emplace(font, text, characterSize);
	mText->setFillColor(sf::Color::White);
	mText->setOutlineColor(sf::Color::Black);
	mText->setOutlineThickness(1.f);

	const sf::FloatRect bounds = mText->getLocalBounds();
	mText->setOrigin({ bounds.position.x, bounds.position.y + bounds.size.y });
}

sf::Vector2f GUI::Bar::getTextOffset() const
{
	return mTextOffset;
}

void GUI::Bar::setTextOffset(sf::Vector2f offset)
{
	mTextOffset = offset;
}

void GUI::Bar::centerOrigin()
{
	setOrigin(mFrameSprite.getLocalBounds().getCenter());
}

void GUI::Bar::processEvents(const sf::Event& event)
{
}

void GUI::Bar::update(sf::Time dt)
{
	mRatio = std::clamp(mGetRatio(), 0.f, 1.f);

	sf::IntRect textureRect = mTextureRect;
	textureRect.size.x = static_cast<int>(mTextureRect.size.x * mRatio);

	mInsideSprite.setTextureRect(textureRect);
}

void GUI::Bar::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (!visible)
		return;

	states.transform *= getTransform();
	target.draw(mFrameSprite, states);
	target.draw(mInsideSprite, states);

	if (!mText)
		return;

	// Only the position is taken from the transform, so the text stays sharp when the bar is scaled.
	const sf::Vector2f corner = states.transform.transformPoint(mFrameSprite.getPosition()) + mTextOffset;
	states.transform = sf::Transform::Identity;
	states.transform.translate({ std::round(corner.x), std::round(corner.y) });
	target.draw(*mText, states);
}
