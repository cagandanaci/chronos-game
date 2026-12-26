#pragma once

#include "GUI_Component.h"
#include "Constants.h"

#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

namespace GUI
{
	class Image : public Component
	{
	public:
		Image(const sf::Texture& texture, const std::string& name = DEFAULT_STRING.data());
		virtual ~Image() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		sf::Sprite mSprite;
	};
}
