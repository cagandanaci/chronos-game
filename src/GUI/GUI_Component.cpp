#include "GUI_Component.h"

namespace
{
	unsigned int GUI_ComponentCounter = 0;
}

GUI::Component::Component(const std::string& name)
	: name(name), mID(GUI_ComponentCounter)
{
	++GUI_ComponentCounter;
}

unsigned int GUI::Component::getID() const
{
	return mID;
}

bool GUI::Component::isSelected() const
{
	return mIsSelected;
}

void GUI::Component::select()
{
	mIsSelected = true;
}

void GUI::Component::deselect()
{
	mIsSelected = false;
}

bool GUI::Component::isActive() const
{
	return mIsActive;
}

void GUI::Component::activate()
{
	mIsActive = true;
}

void GUI::Component::deactivate()
{
	mIsActive = false;
}

void GUI::Component::draw(sf::RenderTarget& target, sf::RenderStates states) const
{}
