#include "GUI_Label.h"

#include <cmath>
#include <cstdint>

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

GUI::Label::Label(const sf::Font& font, const std::string& text, LabelPreset preset)
	: Component(text), mText(font, text)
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
	case LabelPreset::DefaultBlack:
		setCharacterSize(32);
		setFillColor(sf::Color::Black);
		break;
	case LabelPreset::Title:
		setCharacterSize(96);
		setFillColor(sf::Color::White);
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

void GUI::Label::blinkToOpaque(bool blink)
{
	sf::Color fill = mFillColor;
	fill.a = static_cast<std::uint8_t>(static_cast<unsigned>(0.f));
	mText.setFillColor(fill);
	mText.setOutlineColor(fill);

	mBlinkingToOpaque = blink;
	if (blink)
	{
		mBlinkingToTransparent = !blink;
		setBlinking(blink);
	}
}

void GUI::Label::blinkToTransparent(bool blink)
{
	sf::Color fill = mFillColor;
	fill.a = static_cast<std::uint8_t>(static_cast<unsigned>(255.f));
	mText.setFillColor(fill);
	mText.setOutlineColor(fill);

	mBlinkTime = sf::seconds(mFadePeriod) / 2.f;

	mBlinkingToTransparent = blink;
	if (blink)
	{
		mBlinkingToOpaque = !blink;
		mBlinking = blink;
	}
}

void GUI::Label::setTransparent()
{
	mBlinking = false;
	mBlinkingToOpaque = false;
	mBlinkingToTransparent = false;

	sf::Color fill = mFillColor;
	fill.a = 0;
	mText.setFillColor(fill);

	sf::Color outline = mOutlineColor;
	outline.a = 0;
	mText.setOutlineColor(outline);
}

void GUI::Label::setOpaque()
{
	mBlinking = false;
	mBlinkingToOpaque = false;
	mBlinkingToTransparent = false;

	sf::Color fill = mFillColor;
	fill.a = 255.f;
	mText.setFillColor(fill);

	sf::Color outline = mOutlineColor;
	outline.a = 255.f;
	mText.setOutlineColor(outline);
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
	setOrigin(snapToPixel(mText.getLocalBounds().getCenter()));
}

void GUI::Label::setBlinking(bool blinking)
{
	mBlinking = blinking;
	mBlinkTime = sf::Time::Zero;
	if (!blinking)
	{
		mText.setFillColor(mFillColor);
		mText.setOutlineColor(mOutlineColor);
	
		mBlinkingToOpaque = false;
		mBlinkingToTransparent = false;
	}
}

void GUI::Label::setFadePeriod(float seconds)
{
	assert(seconds > 0.f && "Fade period must be positive.");
	mFadePeriod = seconds;
}

void GUI::Label::update(sf::Time dt)
{
	assert((!mBlinkingToOpaque || !mBlinkingToTransparent) && "Label can't both blink to opaque and blink to transparent.\n");

	if (!mBlinking)
	{
#ifdef DEBUG

		if (mBlinkingToOpaque || mBlinkingToTransparent);
		DEBUG_LOG_ONCE("Can't blink to opaque or transparent if blinking is disabled.");

#endif // DEBUG
		return;
	}

	mBlinkTime += dt;
	if (mBlinkTime.asSeconds() >= mFadePeriod / 2.f && mBlinkingToOpaque)
	{
		setBlinking(false);
		return;
	}
	if (mBlinkTime.asSeconds() >= mFadePeriod && mBlinkingToTransparent)
	{
		mText.setFillColor(sf::Color(0.f, 0.f, 0.f, 0.f));
		mText.setOutlineColor(sf::Color(0.f, 0.f, 0.f, 0.f));
		mBlinking = false;

		return;
	}

	const float t = (1.f - std::cos(2.f * PI * mBlinkTime.asSeconds() / mFadePeriod)) / 2.f;
	const auto alpha = static_cast<std::uint8_t>(t * 255.f);

	sf::Color fill = mFillColor;
	fill.a = static_cast<std::uint8_t>(static_cast<unsigned>(fill.a) * alpha / 255);
	mText.setFillColor(fill);

	sf::Color outline = mOutlineColor;
	outline.a = static_cast<std::uint8_t>(static_cast<unsigned>(outline.a) * alpha / 255);
	mText.setOutlineColor(outline);
}

void GUI::Label::processEvents(const sf::Event& event)
{}

void GUI::Label::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(mText, states);
}
