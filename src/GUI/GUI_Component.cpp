#include "GUI_Component.h"

namespace
{
	sf::Vector2f snapToPixel(const sf::Vector2f& position)
	{
		return { std::round(position.x), std::round(position.y) };
	}
}

// Component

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

// Container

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

void GUI::Container::createButtonAsChild(const TextureManager& textureManager, const FontManager& fontManager, const std::string& name)
{
	mChildren.emplace_back(std::make_shared<Button>(textureManager, fontManager, name));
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
		mSelectedChild = index;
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

	// Mouse Activation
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

				if(!mChildren[childIndex]->isActive())
					mChildren[childIndex]->activate();
				else
					mChildren[childIndex]->deactivate();
					
				break;
			}
		}
	}
}

void GUI::Container::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= this->getTransform();
	for (auto& child : mChildren)
	{
		child->draw(target, states);
	}
}

// Button

GUI::Button::Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& string)
	: mNormalTexture(normalTexture),
	mPressedTexture(pressedTexture),
	mName(string),
	mSprite(normalTexture), 
	mText(font, string)
{
	mSprite.setOrigin(mSprite.getLocalBounds().size / 2.f);
}

GUI::Button::Button(const TextureManager& textureManager, const sf::Font& font, const std::string& string)
	: Button(
		textureManager.get(TextureID::NormalButton),
		textureManager.get(TextureID::PressedButton),
		font, string)
{}

GUI::Button::Button(const TextureManager & textureManager, const FontManager & fontManager, const std::string& string)
	: Button(textureManager, fontManager.get(FontID::PixelOp), string)
{}

bool GUI::Button::isSelectable() const
{
	return true;
}

std::optional<sf::FloatRect> GUI::Button::getCollisionBounds() const
{
	return getTransform().transformRect(mSprite.getGlobalBounds());
}

void GUI::Button::select()
{
	Component::select();

	mSprite.setColor(sf::Color(160, 160, 160));
}

void GUI::Button::deselect()
{
	Component::deselect();

	mSprite.setColor(sf::Color::White);
}

void GUI::Button::activate()
{
	Component::activate();
	if (mCallback)
		mCallback();
	if (mIsToggle)
		mSprite.setTexture(mPressedTexture);
	else
		deactivate();
}

void GUI::Button::deactivate()
{
	Component::deactivate();
	if (mIsToggle)
	{
		mSprite.setTexture(mNormalTexture);
		if (isSelected())
		{
			mSprite.setColor(sf::Color(160, 160, 160));
		}
		else
		{
			mSprite.setColor(sf::Color::White);
		}
	}
}

void GUI::Button::setName(const std::string& string)
{
	mName = string;
}

void GUI::Button::setText(const std::string& string)
{
	mText.setString(string);
}

void GUI::Button::setTextColor(const sf::Color& color)
{
	mText.setFillColor(color);
}

void GUI::Button::setTextOutlineColor(const sf::Color& color)
{
	mText.setOutlineColor(color);
}

void GUI::Button::setTextOutlineThickness(float thickness)
{
	mText.setOutlineThickness(thickness);
}

void GUI::Button::setToggle(bool isToggle)
{
	mIsToggle = isToggle;
}

void GUI::Button::setTextOffset(const sf::Vector2f& offset)
{
	mTextOffset = offset;
}

void GUI::Button::setSpriteScale(const sf::Vector2f& scale)
{
	mSprite.setScale(scale);
}

void GUI::Button::setCallback(std::function<void()> callback)
{
	mCallback = callback;
}

std::string GUI::Button::getName() const
{
	return mName;
}

void GUI::Button::processEvents(const std::optional<sf::Event> event)
{
}

void GUI::Button::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	assert(target.getView().getSize() == sf::Vector2f(target.getSize()) && "Button text pixel snapping requires a 1:1 view.");

	states.transform *= getTransform();
	target.draw(mSprite, states);

	const sf::FloatRect textBounds = mText.getLocalBounds();
	const sf::Vector2f textCorner = mSprite.getGlobalBounds().getCenter() + mTextOffset - textBounds.size / 2.f;

	const sf::Vector2f screenCorner = states.transform.transformPoint(textCorner);
	sf::Transform snap;
	snap.translate(snapToPixel(screenCorner) - screenCorner);

	states.transform = snap * states.transform;
	states.transform.translate(textCorner - textBounds.position);
	target.draw(mText, states);
}