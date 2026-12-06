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
		void setName(const std::string& string);
		void setText(const std::string& string);
		void setTextColor(const sf::Color& color);
		void setTextOutlineColor(const sf::Color& color); 
		void setTextOutlineThickness(float thickness);
		void setTextOffset(const sf::Vector2f& offset);
		void setSpriteScale(const sf::Vector2f& scale);

		void setToggle(bool isToggle);
		void setSpriteVisibility(bool isSpriteDrawn);
		
		void setCallback(std::function<void()> callback);

		// Accessors
		std::string getName() const;
		sf::Color getTextColor() const;
		sf::Color getTextOutlineColor() const;
		float getTextOutlineThickness() const;
		sf::Vector2f getTextOffset() const;
		sf::Vector2f getSpriteScale() const;

		bool isToggle() const;
		bool isSpriteDrawn() const;

		virtual void processEvents(const std::optional<sf::Event> event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		const sf::Texture& mNormalTexture;
		const sf::Texture& mPressedTexture;

		std::string mName;
		sf::Sprite mSprite;
		sf::Text mText;

		sf::Vector2f mTextOffset{};
		std::function<void()> mCallback;
		bool mIsSpriteDrawn = true;
		bool mIsToggle = false;
	};
}
