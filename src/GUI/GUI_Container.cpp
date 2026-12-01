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

void GUI::Container::updateHover(const sf::Vector2i& mousePosition)
{
	for (int i = static_cast<int>(mChildren.size()) - 1; i >= 0; --i)
	{
		if (!mChildren[i]->isSelectable())
			continue;

		if (const std::optional bounds = mChildren[i]->getCollisionBounds())
		{
			if (!bounds->contains(sf::Vector2f(mousePosition)))
				continue;

			if (i != mSelectedChild)
			{
				mChildren[i]->select();
				if (mSelectedChild >= 0)
					mChildren[mSelectedChild]->deselect();
				mSelectedChild = i;
			}
			return;
		}
	}

	if (mSelectedChild >= 0)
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
		updateHover(mouseMove->position);

	if (const auto mouseButtonReleased = event->getIf<sf::Event::MouseButtonReleased>())
	{
		if (mouseButtonReleased->button != sf::Mouse::Button::Left)
			return;

		for (int childIndex = static_cast<int>(mChildren.size()) - 1; childIndex >= 0; --childIndex)
		{
			if (!mChildren[childIndex]->isSelectable())
				continue;

			if (const std::optional bounds = mChildren[childIndex]->getCollisionBounds())
			{
				if (!bounds->contains(sf::Vector2f(mouseButtonReleased->position)))
					continue;

				select(childIndex);
				if (!mChildren[childIndex]->isActive())
					mChildren[childIndex]->activate();
				else
					mChildren[childIndex]->deactivate();

				break;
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
