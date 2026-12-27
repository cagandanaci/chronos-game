#include "GUI_Container.h"
#include "GUI_Button.h"
#include "Input.h"

GUI::Container::Container(const std::string& name)
	: Component(name)
{
}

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

	if (!hasSelection())
		select(mChildren.size() - 1);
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

void GUI::Container::selectFirst()
{
	for (size_t i = 0; i < mChildren.size(); ++i)
	{
		if (mChildren[i]->isSelectable())
		{
			select(i);
			return;
		}
	}
}

void GUI::Container::selectNext()
{
	if (!hasSelection())
	{
		selectFirst();
		return;
	}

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
	{
		selectFirst();
		return;
	}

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
	const int index = getIndexOfChild(mousePosition);

	if (index == mSelectedChild)
		return;

	if (index >= 0)
		select(index);

	else if (hasSelection())
	{
		mChildren[mSelectedChild]->deselect();
		mSelectedChild = -1;
	}
}

void GUI::Container::processEvents(const sf::Event& event)
{
	if (const auto mouseMove = event.getIf<sf::Event::MouseMoved>())
	{
		sf::Vector2i pos = mouseMove->position;

		if (!mMouseActive && sf::Vector2f(pos - mLastActiveMousePosition).length() < MOUSE_DEADZONE)
			return;

		mMouseActive = true;
		mLastActiveMousePosition = pos;

		pos = sf::Vector2i(getInverseTransform().transformPoint(sf::Vector2f(pos)));

		updateHover(pos);
	}

	if (const auto mouseButtonReleased = event.getIf<sf::Event::MouseButtonReleased>())
	{
		if (mouseButtonReleased->button != sf::Mouse::Button::Left)
			return;

		sf::Vector2i pos = mouseButtonReleased->position;
		pos = sf::Vector2i(getInverseTransform().transformPoint(sf::Vector2f(pos)));

		int index = getIndexOfChild(pos);
		if (index >= 0 && mChildren[index]->isSelectable())
		{
			select(index);
			toggleChild(index);
		}
	}
}

void GUI::Container::update(sf::Time dt)
{
	if (!mIgnoreRealTimeInput)
		processRealTimeInput();
	mIgnoreRealTimeInput = false;

	for (const auto& child : mChildren)
		child->update(dt);
}

void GUI::Container::processRealTimeInput()
{
	if (Input::isJustPressed(Input::ID::SelectNext))
	{
		selectNext();
		mMouseActive = false;
	}
	else if (Input::isJustPressed(Input::ID::SelectPrevious))
	{
		selectPrevious();
		mMouseActive = false;
	}

	if (hasSelection() && Input::isJustPressed(Input::ID::Accept))
		toggleChild(static_cast<size_t>(mSelectedChild));
}

void GUI::Container::toggleChild(size_t index)
{
	if (!mChildren[index]->isActive())
		mChildren[index]->activate();
	else
		mChildren[index]->deactivate();
}

void GUI::Container::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	for (const auto& child : mChildren)
		child->draw(target, states);
}
