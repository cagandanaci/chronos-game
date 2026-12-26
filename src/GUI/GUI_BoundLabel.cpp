#include "GUI_BoundLabel.h"

GUI::BoundLabel::BoundLabel(const sf::Font& font, const std::function<std::string()>& textGetter, const std::string& name, LabelPreset preset)
	: Label(font, textGetter(), preset), mGetText(textGetter)
{
	// Label uses its text as the name, but this text changes.
	Component::name = name;
}

void GUI::BoundLabel::update(sf::Time dt)
{
	setText(mGetText());

	Label::update(dt);
}
