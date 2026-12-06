#include "GUI_Label.h"

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

GUI::Label::Label(const sf::Font& font, const std::string& text, LabelPreset preset)
	: mName(text), mText(font, text)
{
	applyPreset(preset);
}

void GUI::Label::applyPreset(LabelPreset preset)
{
	switch (preset)
	{
	case LabelPreset::Default:
		setCharacterSize(32);
		setFillColor(sf::Color::White);
		setOutlineColor(sf::Color::Black);
		setOutlineThickness(1.f);
		break;
	case LabelPreset::Title:
		setCharacterSize(96);
		setFillColor(sf::Color(190, 0, 0));
		setOutlineColor(sf::Color::Black);
		setOutlineThickness(2.f);
		break;
	}
}

bool GUI::Label::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::Label::getCollisionBounds() const
{
	return std::nullopt;
}

void GUI::Label::setName(const std::string& name)
{
	mName = name;
}

void GUI::Label::setText(const std::string& text)
{
	mText.setString(text);
}

void GUI::Label::setCharacterSize(unsigned size)
{
	mText.setCharacterSize(size);
}

void GUI::Label::setFillColor(const sf::Color& color)
{
	mFillColor = color;
	mText.setFillColor(color);
}

void GUI::Label::setOutlineColor(const sf::Color& color)
{
	mOutlineColor = color;
	mText.setOutlineColor(color);
}

void GUI::Label::setOutlineThickness(float thickness)
{
	mText.setOutlineThickness(thickness);
}

std::string GUI::Label::getName() const
{
	return mName;
}

sf::String GUI::Label::getText() const
{
	return mText.getString();
}

unsigned GUI::Label::getCharacterSize() const
{
	return mText.getCharacterSize();
}

sf::Color GUI::Label::getFillColor() const
{
	return mText.getFillColor();
}

sf::Color GUI::Label::getOutlineColor() const
{
	return mText.getOutlineColor();
}

float GUI::Label::getOutlineThickness() const
{
	return mText.getOutlineThickness();
}

void GUI::Label::centerOrigin()
{
	const sf::FloatRect bounds = mText.getLocalBounds();
	setOrigin(snapToPixel(bounds.position + bounds.size / 2.f));
}

void GUI::Label::setBlinking(bool blinking)
{
	mIsBlinking = blinking;
	mBlinkTime = sf::Time::Zero;
	if (!mIsBlinking)
	{
		mText.setFillColor(mFillColor);
		mText.setOutlineColor(mOutlineColor);
	}
}

void GUI::Label::update(sf::Time dt)
{
	if (!mIsBlinking)
		return;

	mBlinkTime += dt;
	const float t = (1.f - std::cos(2.f * PI * mBlinkTime.asSeconds() / FADE_PERIOD)) / 2.f;
	const auto alpha = static_cast<std::uint8_t>(t * 255.f);

	sf::Color fill = mFillColor;
	fill.a = static_cast<std::uint8_t>(static_cast<unsigned>(fill.a) * alpha / 255);
	mText.setFillColor(fill);

	sf::Color outline = mOutlineColor;
	outline.a = static_cast<std::uint8_t>(static_cast<unsigned>(outline.a) * alpha / 255);
	mText.setOutlineColor(outline);
}

void GUI::Label::processEvents(const std::optional<sf::Event> event)
{}

void GUI::Label::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(mText, states);
}
