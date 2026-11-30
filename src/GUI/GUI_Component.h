#pragma once

#include "ResourceManager.h"

/*====================================================
*					GUI COMPONENTS
====================================================*/

namespace GUI
{
	// Every GUI Component will be derived from the GUI::Component abstract class

	class Component : public sf::Drawable, public sf::Transformable
	{
	public:
		using Ptr = std::shared_ptr<Component>; // Use of a shared pointer in this instance is for more flexibity as identical components can exist.

		Component() = default;
		virtual ~Component() = default;

		virtual bool isSelectable() const = 0;
		// Returns bounds that can be used to detect collision with cursor, or returns std::nullopt.
		virtual std::optional<sf::FloatRect> getCollisionBounds() const = 0;

		bool isSelected() const;
		virtual void select();
		virtual void deselect();

		virtual bool isActive() const;
		virtual void activate();
		virtual void deactivate();

		virtual void processEvents(const std::optional<sf::Event> event) = 0;

		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		bool mIsSelected = false;
		bool mIsActive = false;
	};

	// Container: A component that holds other components

	class Container : public Component
	{
	public:
		Container() = default;
		virtual ~Container() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		// Returns true if a child of conteiner is selected (if mSelectedChild is not negative).
		bool hasSelection() const;

		void addToChildren(Component::Ptr component);
		// Specialized way to add button components.
		void createButtonAsChild(const TextureManager& textureManager, const FontManager& fontManager, const std::string& name = "default");
		
		const std::vector<Component::Ptr>& getChildren() const;
		Component::Ptr getChild(const size_t index) const;

		void select(size_t index);
		void selectPrevious();
		void selectNext();
		void updateHover(const sf::Vector2i& mousePosition);

		virtual void processEvents(const std::optional<sf::Event> event) override;

		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		std::vector<Component::Ptr> mChildren{};
		int mSelectedChild = -1;
	};

	class Button : public Component
	{
	public:
		Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& string = "default");
		Button(const TextureManager& textureManager, const sf::Font& font, const std::string& string = "default");
		Button(const TextureManager& textureManager, const FontManager& fontManager, const std::string& string = "default");

		virtual ~Button() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		virtual void select() override;
		virtual void deselect() override;

		virtual void activate() override;
		virtual void deactivate() override;

		void setName(const std::string& string);
		void setText(const std::string& string);
		void setTextColor(const sf::Color& color);
		void setTextOutlineColor(const sf::Color& color);
		void setTextOutlineThickness(float thickness);
		void setToggle(bool isToggle);

		// Offset from the button's center, in button-local coordinates.
		void setTextOffset(const sf::Vector2f& offset);

		// Scale only the sprite; scaling the button would also scale and blur the text.
		void setSpriteScale(const sf::Vector2f& scale);

		void setCallback(std::function<void()> callback);

		std::string getName() const;

		virtual void processEvents(const std::optional<sf::Event> event) override;

		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:

/*==================================================================
*							MEMBER DATA
*=================================================================*/

		const sf::Texture& mNormalTexture;
		const sf::Texture& mPressedTexture;

		std::string mName;

		sf::Sprite mSprite;
		sf::Text mText;
		sf::Vector2f mTextOffset{};

		std::function<void()> mCallback;

		bool mIsToggle = false; // A toggle is a button that stays on when activated until explicitly deactivated.
	};
}