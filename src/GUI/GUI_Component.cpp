#include "GUI_Component.h"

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

void GUI::Container::processEvents(const std::optional<sf::Event> event)
{
	if (!event)
		return;

	// Mouse Selection
	if (const auto mouseMove = event->getIf<sf::Event::MouseMoved>())
	{
		bool isMouseOnAButton = false;

		for (int i = 0; i < static_cast<int>(mChildren.size()); ++i)
		{
			if (!mChildren[i]->isSelectable())
				continue;

			if (const std::optional bounds = mChildren[i]->getCollisionBounds())
			{
				if (!(bounds->contains(sf::Vector2f(mouseMove->position))))
					continue;

				isMouseOnAButton = true;

				if (i == mSelectedChild)
					break;

				mChildren[i]->select();
				
				if(mSelectedChild >= 0)
					mChildren[mSelectedChild]->deselect();

				mSelectedChild = i;

				break;
			}
		}

		if (!isMouseOnAButton && mSelectedChild >= 0)
		{
			mChildren[mSelectedChild]->deselect();
			mSelectedChild = -1;
		}
	}

	// Mouse Activation
	if (const auto mouseButtonReleased = event->getIf<sf::Event::MouseButtonReleased>())
	{
		if (mouseButtonReleased->button != sf::Mouse::Button::Left)
			return;

		for (int childIndex = mChildren.size() - 1; childIndex >= 0; --childIndex)
		{
			if (!mChildren[childIndex]->isSelectable())
				continue;

			if (const std::optional bounds = mChildren[childIndex]->getCollisionBounds())
			{
				if (!bounds->contains(sf::Vector2f(mouseButtonReleased->position)))
					continue;

				select(childIndex);
				mChildren[childIndex]->activate();
				break;
			}
		}
	}
}

void GUI::Container::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	for (size_t i = 0; i < mChildren.size(); i++)
	{
		mChildren[i]->draw(target, states);
	}
}

// Button

GUI::Button::Button(const sf::Texture& normalTexture, const sf::Texture& selectedTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& string)
	: mNormalTexture(normalTexture),
	mSelectedTexture(selectedTexture),
	mPressedTexture(pressedTexture),
	mName(string),
	mSprite(normalTexture), 
	mText(font, string)
{
	mSprite.setOrigin(mSprite.getLocalBounds().size / 2.f);
	mText.setOrigin(mText.getGlobalBounds().size / 2.f);
	mText.setPosition(mSprite.getPosition());
}

GUI::Button::Button(const TextureManager& textureManager, const sf::Font& font, const std::string& string)
	: Button(
		textureManager.get(TextureID::NormalButton),
		textureManager.get(TextureID::SelectedButton),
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

	mSprite.setTexture(mSelectedTexture);
}

void GUI::Button::deselect()
{
	Component::deselect();

	mSprite.setTexture(mNormalTexture);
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
		if (isSelected())
			mSprite.setTexture(mSelectedTexture);
		else
			mSprite.setTexture(mNormalTexture);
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

void GUI::Button::setCallback(std::function<void()> callback)
{
	mCallback = callback;
}

std::string GUI::Button::getName() const
{
	return mName;
}

sf::Text& GUI::Button::getText()
{
	return mText;
}

const sf::Text& GUI::Button::getText() const
{
	return mText;
}

sf::Sprite& GUI::Button::getSprite()
{
	return mSprite;
}

const sf::Sprite& GUI::Button::getSprite() const
{
	return mSprite;
}

void GUI::Button::processEvents(const std::optional<sf::Event> event)
{
}

void GUI::Button::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	states.transform *= getTransform();
	target.draw(mSprite, states);

	sf::Text centeredText = mText;
	const sf::FloatRect textBounds = centeredText.getLocalBounds();
	centeredText.setOrigin(textBounds.position + textBounds.size / 2.f);

	const sf::FloatRect spriteBounds = mSprite.getLocalBounds();
	const sf::Vector2f spriteCenter = mSprite.getTransform().transformPoint(spriteBounds.size / 2.f);
	centeredText.setPosition(spriteCenter);
	target.draw(centeredText, states);
}
