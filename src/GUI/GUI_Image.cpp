#include "GUI_Image.h"

GUI::Image::Image(const sf::Texture& texture, const std::string& name)
	: Component(name), mSprite(texture)
{
}

bool GUI::Image::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::Image::getCollisionBounds() const
{
	return std::nullopt;
}

void GUI::Image::processEvents(const sf::Event& event)
{
}

void GUI::Image::update(sf::Time dt)
{
}

void GUI::Image::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(mSprite, states);
}
