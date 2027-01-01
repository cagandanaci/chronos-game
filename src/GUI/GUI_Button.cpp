#include "GUI_Button.h"
#include "SoundPlayer.h"

#include <cassert>
#include <cmath>

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

GUI::Button::Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& text, ButtonPreset preset)
	: Component(text),
	mNormalTexture(normalTexture),
	mPressedTexture(pressedTexture),
	mSprite(normalTexture),
	mText(font, text)
{
	mSprite.setOrigin(mSprite.getLocalBounds().getCenter());
	applyPreset(preset);
}

GUI::Button::Button(const TextureManager& textureManager, const sf::Font& font, const std::string& text, ButtonPreset preset)
	: Button(textureManager.get(TextureID::NormalButton), textureManager.get(TextureID::PressedButton), font, text, preset)
{}

GUI::Button::Button(const TextureManager& textureManager, const FontManager& fontManager, const std::string& text, ButtonPreset preset)
	: Button(textureManager, fontManager.get(FontID::PixelOp), text, preset)
{}

void GUI::Button::applyPreset(ButtonPreset preset)
{
	switch (preset)
	{
	case ButtonPreset::Default:
		mIsSpriteVisible = true;
		setSpriteScale({ 3.5f, 3.f });
		setTextCharacterSize(32);
		setTextColor(sf::Color::Black);
		setTextOffset({ 0.f, -2.5f });
		setTextOutlineThickness(0.2f);
		break;
	case ButtonPreset::TextOnly:
		mIsSpriteVisible = false;
		setTextCharacterSize(32);
		setTextColor(sf::Color::White);
		setTextOutlineColor(sf::Color::Black);
		setTextOutlineThickness(0.2f);
		break;
	}
}

bool GUI::Button::isSelectable() const
{
	return mIsSelectable;
}

void GUI::Button::setSelectable(bool selectable)
{
	mIsSelectable = selectable;

	if (mIsSelectable)
		applyDeselectedColors();
	else
		applySelectedColors();
}

std::optional<sf::FloatRect> GUI::Button::getCollisionBounds() const
{
	if (mIsSpriteVisible)
		return getTransform().transformRect(mSprite.getGlobalBounds());
	else
	{
		sf::FloatRect bounds = mText.getLocalBounds();
		bounds.position = getTextCorner();
		return getTransform().transformRect(bounds);
	}
}

void GUI::Button::select()
{
	Component::select();
	mSprite.setColor(BUTTON_SPRITE_SELECTION_COLOR);

	sf::Color selectedColor = mDeselectedTextFillColor;
	selectedColor *= BUTTON_TEXT_SELECTION_COLOR;
	mText.setFillColor(selectedColor);
}

void GUI::Button::deselect()
{
	Component::deselect();
	applyDeselectedColors();
}

void GUI::Button::applySelectedColors()
{
	if (mIsSelectable)
		return;

	mSprite.setColor(BUTTON_SPRITE_SELECTION_COLOR);
	
	sf::Color selectedColor = mDeselectedTextFillColor;
	selectedColor *= BUTTON_TEXT_SELECTION_COLOR;
	mText.setFillColor(selectedColor);
}

void GUI::Button::applyDeselectedColors()
{
	mSprite.setColor(sf::Color::White);

	mText.setFillColor(mDeselectedTextFillColor);
}

void GUI::Button::activate()
{
	Component::activate();

	SoundPlayer::play(SoundID::Confirm, 10.f);

	if (mCallback)
		mCallback();
	if (mIsToggle)
		mSprite.setTexture(mPressedTexture);
	else
		deactivate();
}

void GUI::Button::deactivate()
{
	Component::deactivate();
	if (mIsToggle)
	{
		mSprite.setTexture(mNormalTexture);
		mSprite.setColor(isSelected() ? BUTTON_SPRITE_SELECTION_COLOR : sf::Color::White);
		mText.setFillColor(isSelected() ? BUTTON_TEXT_SELECTION_COLOR : mDeselectedTextFillColor);
	}
}

void GUI::Button::setText(const std::string& string)
{
	mText.setString(string);
}

void GUI::Button::setTextColor(const sf::Color& color)
{
	mText.setFillColor(color);
	mDeselectedTextFillColor = color;
}

void GUI::Button::setTextOutlineColor(const sf::Color& color)
{
	mText.setOutlineColor(color);
}

void GUI::Button::setTextOutlineThickness(float thickness)
{
	mText.setOutlineThickness(thickness);
}

void GUI::Button::setTextOffset(const sf::Vector2f& offset)
{
	mTextOffset = offset;
}

void GUI::Button::setTextCharacterSize(const float characterSize) 
{
	mText.setCharacterSize(characterSize);
}

void GUI::Button::setSpriteScale(const sf::Vector2f& scale)
{
	mSprite.setScale(scale);
}

void GUI::Button::setCallback(std::function<void()> callback)
{
	mCallback = callback;
}

sf::Color GUI::Button::getTextColor() const
{
	return mDeselectedTextFillColor;
}

sf::Color GUI::Button::getTextOutlineColor() const
{
	return mText.getOutlineColor();
}

float GUI::Button::getTextOutlineThickness() const
{
	return mText.getOutlineThickness();
}

sf::Vector2f GUI::Button::getTextCorner() const
{
	const sf::FloatRect textBounds = mText.getLocalBounds();
	sf::Vector2f textCorner = mSprite.getGlobalBounds().getCenter() + mTextOffset - textBounds.size / 2.f;
	return textCorner;
}

sf::Vector2f GUI::Button::getTextOffset() const
{
	return mTextOffset;
}

float GUI::Button::getTextCharacterSize() const
{
	return mText.getCharacterSize();
}

sf::Vector2f GUI::Button::getSpriteScale() const
{
	return mSprite.getScale();
}

void GUI::Button::update(sf::Time)
{}

void GUI::Button::processEvents(const sf::Event& event)
{}

void GUI::Button::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	assert(target.getView().getSize() == sf::Vector2f(target.getSize()) && "Button text pixel snapping requires a 1:1 view.");

	states.transform *= getTransform();
	if(mIsSpriteVisible)
		target.draw(mSprite, states);

	const sf::Vector2f textCorner = getTextCorner();

	const sf::Vector2f screenCorner = states.transform.transformPoint(textCorner);
	sf::Transform snap;
	snap.translate(snapToPixel(screenCorner) - screenCorner);

	states.transform = snap * states.transform;
	states.transform.translate(textCorner - mText.getLocalBounds().position);
	target.draw(mText, states);
}
