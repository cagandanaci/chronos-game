#pragma once

#include "GUI_Component.h"

namespace GUI
{
	class Label : public Component
	{
	public:
		using Ptr = std::shared_ptr<Label>;

		Label(const sf::Font& font, const std::string& text = "");
		virtual ~Label() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		void setText(const std::string& text);
		void setCharacterSize(unsigned size);
		void setFillColor(const sf::Color& color);
		void setOutlineColor(const sf::Color& color);
		void setOutlineThickness(float thickness);
		void setBlinking(bool blinking);
		void centerOrigin();

		virtual void processEvents(const std::optional<sf::Event> event) override;
		// For blinking texts
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		sf::Text mText;
		sf::Color mFillColor = sf::Color::White;
		sf::Color mOutlineColor = sf::Color::White;
		sf::Time mBlinkTime = sf::Time::Zero;
		bool mIsBlinking = false;
	};
}
