#include "GUI_Button.h"

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

GUI::Button::Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& string, ButtonPreset preset)
	: mNormalTexture(normalTexture),
	mPressedTexture(pressedTexture),
	mName(string),
	mSprite(normalTexture),
	mText(font, string)
{
	mSprite.setOrigin(mSprite.getLocalBounds().size / 2.f);
	applyPreset(preset);
}

void GUI::Button::applyPreset(ButtonPreset preset)
{
	switch (preset)
	{
	case ButtonPreset::Default:
		setSpriteScale({ 3.5f, 3.f });
		setTextColor(sf::Color::Black);
		setTextOffset({ 0.f, -2.5f });
		setTextOutlineThickness(0.2f);
		break;
	case ButtonPreset::TextOnly:
		setSpriteVisibility(false);
		setTextColor(sf::Color::Black);
		setTextOutlineThickness(0.2f);
		break;
	}
}

GUI::Button::Button(const TextureManager& textureManager, const sf::Font& font, const std::string& string, ButtonPreset preset)
	: Button(textureManager.get(TextureID::NormalButton), textureManager.get(TextureID::PressedButton), font, string, preset)
{}

GUI::Button::Button(const TextureManager& textureManager, const FontManager& fontManager, const std::string& string, ButtonPreset preset)
	: Button(textureManager, fontManager.get(FontID::PixelOp), string, preset)
{}

bool GUI::Button::isSelectable() const
{
	return true;
}

std::optional<sf::FloatRect> GUI::Button::getCollisionBounds() const
{
	return getTransform().transformRect(mSprite.getGlobalBounds());
}

void GUI::Button::select()
{
	Component::select();
	mSprite.setColor(sf::Color(160, 160, 160));
}

void GUI::Button::deselect()
{
	Component::deselect();
	mSprite.setColor(sf::Color::White);
}

void GUI::Button::activate()
{
	Component::activate();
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
		mSprite.setColor(isSelected() ? sf::Color(160, 160, 160) : sf::Color::White);
	}
}

void GUI::Button::setName(const std::string& string)
{
	mName = string;
}

void GUI::Button::setText(const std::string& string)
{
	mText.setString(string);
}

void GUI::Button::setTextColor(const sf::Color& color)
{
	mText.setFillColor(color);
}

void GUI::Button::setTextOutlineColor(const sf::Color& color)
{
	mText.setOutlineColor(color);
}

void GUI::Button::setTextOutlineThickness(float thickness)
{
	mText.setOutlineThickness(thickness);
}

void GUI::Button::setToggle(bool isToggle)
{
	mIsToggle = isToggle;
}

void GUI::Button::setTextOffset(const sf::Vector2f& offset)
{
	mTextOffset = offset;
}

void GUI::Button::setSpriteScale(const sf::Vector2f& scale)
{
	mSprite.setScale(scale);
}

void GUI::Button::setSpriteVisibility(bool isSpriteDrawn)
{
	mIsSpriteDrawn = isSpriteDrawn;
}

void GUI::Button::setCallback(std::function<void()> callback)
{
	mCallback = callback;
}

std::string GUI::Button::getName() const
{
	return mName;
}

bool GUI::Button::isToggle() const
{
	return mIsToggle;
}

bool GUI::Button::isSpriteDrawn() const
{
	return mIsSpriteDrawn;
}

sf::Color GUI::Button::getTextColor() const
{
	return mText.getFillColor();
}

sf::Color GUI::Button::getTextOutlineColor() const
{
	return mText.getOutlineColor();
}

float GUI::Button::getTextOutlineThickness() const
{
	return mText.getOutlineThickness();
}

sf::Vector2f GUI::Button::getTextOffset() const
{
	return mTextOffset;
}

sf::Vector2f GUI::Button::getSpriteScale() const
{
	return mSprite.getScale();
}

void GUI::Button::update(sf::Time)
{}

void GUI::Button::processEvents(const std::optional<sf::Event> event)
{}

void GUI::Button::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	assert(target.getView().getSize() == sf::Vector2f(target.getSize()) && "Button text pixel snapping requires a 1:1 view.");

	states.transform *= getTransform();
	target.draw(mSprite, states);

	const sf::FloatRect textBounds = mText.getLocalBounds();
	const sf::Vector2f textCorner = mSprite.getGlobalBounds().getCenter() + mTextOffset - textBounds.size / 2.f;

	const sf::Vector2f screenCorner = states.transform.transformPoint(textCorner);
	sf::Transform snap;
	snap.translate(snapToPixel(screenCorner) - screenCorner);

	states.transform = snap * states.transform;
	states.transform.translate(textCorner - textBounds.position);
	target.draw(mText, states);
}
