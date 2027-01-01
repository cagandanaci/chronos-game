#pragma once

#include "GUI_Component.h"
#include "ResourceManager.h"
#include "Constants.h"

#include <functional>
#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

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
		Button(const sf::Texture& normalTexture, const sf::Texture& pressedTexture, const sf::Font& font, const std::string& text = DEFAULT_STRING.data(), ButtonPreset preset = ButtonPreset::Default);
		Button(const TextureManager& textureManager, const sf::Font& font, const std::string& text = DEFAULT_STRING.data(), ButtonPreset preset = ButtonPreset::Default);
		Button(const TextureManager& textureManager, const FontManager& fontManager, const std::string& text = DEFAULT_STRING.data(), ButtonPreset preset = ButtonPreset::Default);
		virtual ~Button() = default;

		void applyPreset(ButtonPreset preset);

		virtual bool isSelectable() const override;
		// A button that isn't selectable looks selected. Call it before adding the button to a container.
		void setSelectable(bool selectable);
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
		void setTextCharacterSize(const float characterSize);

		// Do not use setScale on a button; use setSpriteScale instead.
		void setSpriteScale(const sf::Vector2f& scale);

		void setCallback(std::function<void()> callback);

		// Accessors
		sf::Color getTextColor() const;
		sf::Color getTextOutlineColor() const;
		float getTextOutlineThickness() const;
		// Returns the position of the text's top-left corner.
		sf::Vector2f getTextCorner() const;
		// Text's offset from the sprite's center.
		sf::Vector2f getTextOffset() const;
		float getTextCharacterSize() const;
		sf::Vector2f getSpriteScale() const;

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		// Decides if the sprite of the button is visible
		bool mIsSpriteVisible = true;
		// Decides if a button is a toggle.
		// A toggle is a button that does not deactivate automatically after getting activated.
		// It needs to be explicitly deactivated.
		bool mIsToggle = false;
	private:
		void applySelectedColors();
		void applyDeselectedColors();

		const sf::Texture& mNormalTexture;
		const sf::Texture& mPressedTexture;

		sf::Sprite mSprite;
		sf::Text mText;
		sf::Color mDeselectedTextFillColor;

		sf::Vector2f mTextOffset{};
		bool mIsSelectable = true;
		std::function<void()> mCallback;
	};
}
