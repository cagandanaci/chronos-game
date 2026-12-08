#pragma once

#include "GUI_Component.h"
#include "ResourceManager.h"

namespace GUI
{
	enum class ButtonPreset
	{
		Default,
		TextOnly
	};

	class Button : public Component
	{
	public:
		Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& string = "default", ButtonPreset preset = ButtonPreset::Default);
		Button(const TextureManager& textureManager, const sf::Font& font, const std::string& string = "default", ButtonPreset preset = ButtonPreset::Default);
		Button(const TextureManager& textureManager, const FontManager& fontManager, const std::string& string = "default", ButtonPreset preset = ButtonPreset::Default);
		virtual ~Button() = default;

		void applyPreset(ButtonPreset preset);

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		virtual void select() override;
		virtual void deselect() override;
		virtual void activate() override;
		virtual void deactivate() override;

		// Modifiers
		void setText(const std::string& string);
		void setTextColor(const sf::Color& color);
		void setTextOutlineColor(const sf::Color& color); 
		void setTextOutlineThickness(float thickness);
		void setTextOffset(const sf::Vector2f& offset);
		// Do not use the setScale on a button, use setSpriteScale instead.
		void setSpriteScale(const sf::Vector2f& scale);

		void setCallback(std::function<void()> callback);

		// Accessors;
		sf::Color getTextColor() const;
		sf::Color getTextOutlineColor() const;
		float getTextOutlineThickness() const;
		// Returns the position where the texts top left corner is located.
		sf::Vector2f getTextCorner() const;
		// Text's offset from the sprite's center.
		sf::Vector2f getTextOffset() const;
		sf::Vector2f getSpriteScale() const;

		virtual void processEvents(const std::optional<sf::Event> event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		// The name of a button.
		std::string mName;
		// Decides if the sprite of the button is visible
		bool mIsSpriteVisible = true;
		// Decides if a button is a toggle.
		// A toggle is a button that does not deactivate automatically after getting activated.
		// It needs to be explicitly deactivated.
		bool mIsToggle = false;
	private:
		const sf::Texture& mNormalTexture;
		const sf::Texture& mPressedTexture;

		sf::Sprite mSprite;
		sf::Text mText;
		sf::Color mDeselectedTextFillColor;

		sf::Vector2f mTextOffset{};
		std::function<void()> mCallback;
	};
}
