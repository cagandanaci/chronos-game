#pragma once

#include "GUI_Component.h"
#include "Constants.h"

#include <memory>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

namespace GUI
{
	enum class LabelPreset
	{
		Default,
		DefaultBlack,
		Title
	};

	class Label : public Component
	{
	public:
		using Ptr = std::shared_ptr<Label>;

		Label(const sf::Font& font, const std::string& text = DEFAULT_STRING.data(), LabelPreset preset = LabelPreset::Default);
		virtual ~Label() = default;

		void applyPreset(LabelPreset preset);

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;
		
		// Modifiers

		void setText(const std::string& text);
		void setCharacterSize(unsigned size);
		void setFillColor(const sf::Color& color);
		void setOutlineColor(const sf::Color& color);
		void setOutlineThickness(float thickness);
		void setBlinking(bool blinking);

		void setFadePeriod(float seconds);

		void blinkToOpaque(bool blink);
		void blinkToTransparent(bool blink);

		void setTransparent();
		void setOpaque();

		// Accessors

		sf::String getText() const;
		unsigned getCharacterSize() const;
		sf::Color getFillColor() const;
		sf::Color getOutlineColor() const;
		float getOutlineThickness() const;

		void centerOrigin();
		virtual void processEvents(const sf::Event& event) override;

		// Handles updating blinking text, does nothing if text isn't blinking.
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		// Name of the label
		std::string name;

	private:
		sf::Text mText;
		sf::Color mFillColor = sf::Color::White;
		sf::Color mOutlineColor = sf::Color::White;
		sf::Time mBlinkTime = sf::Time::Zero;
		// The period of one fade in and out, in seconds.
		float mFadePeriod = FADE_PERIOD;

		bool mBlinking = false;
		bool mBlinkingToOpaque = false;
		bool mBlinkingToTransparent = false;
	};
}
