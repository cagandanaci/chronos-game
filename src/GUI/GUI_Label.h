#pragma once

#include "GUI_Component.h"

namespace GUI
{
	enum class LabelPreset
	{
		Default,
		Title
	};

	class Label : public Component
	{
	public:
		using Ptr = std::shared_ptr<Label>;

		Label(const sf::Font& font, const std::string& text = "", LabelPreset preset = LabelPreset::Default);
		virtual ~Label() = default;

		void applyPreset(LabelPreset preset);

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;
		
		// Modifiers

		void setName(const std::string& name);
		void setText(const std::string& text);
		void setCharacterSize(unsigned size);
		void setFillColor(const sf::Color& color);
		void setOutlineColor(const sf::Color& color);
		void setOutlineThickness(float thickness);
		void setBlinking(bool blinking);

		// Accessors

		std::string getName() const;
		sf::String getText() const;
		unsigned getCharacterSize() const;
		sf::Color getFillColor() const;
		sf::Color getOutlineColor() const;
		float getOutlineThickness() const;
		void centerOrigin();

		virtual void processEvents(const std::optional<sf::Event> event) override;

		// Handles updating blinking text, does nothing if text isn't blinking.
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		std::string mName;

		sf::Text mText;
		sf::Color mFillColor = sf::Color::White;
		sf::Color mOutlineColor = sf::Color::White;
		sf::Time mBlinkTime = sf::Time::Zero;

		bool mIsBlinking = false;
	};
}
