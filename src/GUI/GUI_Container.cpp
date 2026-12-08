#include "GUI_Container.h"
#include "GUI_Button.h"

bool GUI::Container::isSelectable() const
{
	return false;
}

std::optional<sf::FloatRect> GUI::Container::getCollisionBounds() const
{
	return std::nullopt;
}

bool GUI::Container::hasSelection() const
{
	return mSelectedChild >= 0;
}

void GUI::Container::addToChildren(Component::Ptr component)
{
	mChildren.push_back(component);
}

const std::vector<GUI::Component::Ptr>& GUI::Container::getChildren() const
{
	return mChildren;
}

GUI::Component::Ptr GUI::Container::getChild(const size_t index) const
{
	return mChildren.at(index);
}

void GUI::Container::select(size_t index)
{
	if (mChildren[index]->isSelectable())
	{
		if (hasSelection())
			mChildren[mSelectedChild]->deselect();
		mChildren[index]->select();
		mSelectedChild = static_cast<int>(index);
	}
}

void GUI::Container::selectNext()
{
	if (!hasSelection())
		return;

	size_t next = static_cast<size_t>(mSelectedChild);
	do
	{
		next = (next + 1) % mChildren.size();
	} while (!mChildren[next]->isSelectable());

	select(next);
}

void GUI::Container::selectPrevious()
{
	if (!hasSelection())
		return;

	size_t prev = static_cast<size_t>(mSelectedChild);
	do
	{
		prev = (prev + mChildren.size() - 1) % mChildren.size();
	} while (!mChildren[prev]->isSelectable());

	select(prev);
}

int GUI::Container::getIndexOfChild(const sf::Vector2i position)
{
	for (int i = static_cast<int>(mChildren.size()) - 1; i >= 0; --i)
	{
		if (const std::optional bounds = mChildren[i]->getCollisionBounds())
		{
			if (!bounds->contains(sf::Vector2f(position)))
				continue;

			return i;
		}
	}
	return -1;
}

void GUI::Container::updateHover(const sf::Vector2i& mousePosition)
{
	int index = getIndexOfChild(mousePosition);

	if (mSelectedChild == index)
		return;

	if(index >= 0)
	{
		if (!mChildren[index]->isSelectable())
			return;

		mChildren[index]->select();
		if (mSelectedChild >= 0)
			mChildren[mSelectedChild]->deselect();
		mSelectedChild = index;
	}	

	else if (mSelectedChild >= 0)
	{
		mChildren[mSelectedChild]->deselect();
		mSelectedChild = -1;
	}
}

void GUI::Container::processEvents(const std::optional<sf::Event> event)
{
	if (!event)
		return;

	if (const auto mouseMove = event->getIf<sf::Event::MouseMoved>())
	{
		sf::Vector2i pos = mouseMove->position;
		pos = sf::Vector2i(getInverseTransform().transformPoint(sf::Vector2f(pos)));

		updateHover(pos);
	}

	if (const auto mouseButtonReleased = event->getIf<sf::Event::MouseButtonReleased>())
	{
		if (mouseButtonReleased->button != sf::Mouse::Button::Left)
			return;

		sf::Vector2i pos = mouseButtonReleased->position;
		pos = sf::Vector2i(getInverseTransform().transformPoint(sf::Vector2f(pos)));

		int index = getIndexOfChild(pos);
		if (index >= 0 && mChildren[index]->isSelectable())
		{
			if (const std::optional bounds = mChildren[index]->getCollisionBounds())
			{
				if (bounds->contains(sf::Vector2f(pos)))
				{
					select(index);
					if (!mChildren[index]->isActive())
						mChildren[index]->activate();
					else
						mChildren[index]->deactivate();
				}
			}
		}
	}
}

void GUI::Container::update(sf::Time dt)
{
	for (const auto& child : mChildren)
		child->update(dt);
}

void GUI::Container::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	for (const auto& child : mChildren)
		child->draw(target, states);
}
