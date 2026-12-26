#pragma once

#include "GUI_Component.h"
#include "ResourceManager.h"
#include "Constants.h"

#include <cassert>
#include <functional>
#include <optional>
#include <string>
#include <type_traits>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						GUI::BAR CLASS
*===============================================================
*/

namespace GUI
{
	class Bar : public Component
	{
	public:
		template <typename BoundType>
		Bar(const sf::Texture& frameTexture, const sf::Texture& insideTexture, const std::function<float()> boundVariableGetter, const BoundType maxBoundVariable, const std::string& name = DEFAULT_STRING.data());

		template <typename BoundType>
		Bar(const TextureManager& textureManager, const std::function<float()> boundVariableGetter, const BoundType maxBoundVariable, const std::string& name = DEFAULT_STRING.data());

		virtual ~Bar() = default;

		virtual bool isSelectable() const override;
		virtual std::optional<sf::FloatRect> getCollisionBounds() const override;

		float getBoundVariable() const;

		sf::Vector2f getInsideOffset() const;

		void setInsideOffset(sf::Vector2f offset);

		// The bar has no text until this is called. The text isn't scaled with the bar.
		void setText(const sf::Font& font, const std::string& text, unsigned characterSize = DEFAULT_BAR_TEXT_SIZE);

		sf::Vector2f getTextOffset() const;
		// Sets the offset from the bar's top left corner, in screen pixels.
		void setTextOffset(sf::Vector2f offset);

		void centerOrigin();

		virtual void processEvents(const sf::Event& event) override;
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

		// The bar isn't drawn if false. It still updates.
		bool visible = true;
	
	private:
		sf::Sprite mFrameSprite;
		sf::Sprite mInsideSprite;

		sf::Vector2f mInsideOffset = DEFAULT_HEALTH_BAR_OFFSET;
		const sf::IntRect mTextureRect = mInsideSprite.getTextureRect();

		// Optional because sf::Text can't be created without a font.
		std::optional<sf::Text> mText;
		sf::Vector2f mTextOffset = DEFAULT_BAR_TEXT_OFFSET;

		std::function<float()> mGetBoundVariable;
		const float mMaxBoundVariable;
		float mRatio = 1;
	};

	template<typename BoundType>
	Bar::Bar(const sf::Texture& frameTexture, const sf::Texture& insideTexture, const std::function<float()> boundVariableGetter, const BoundType maxBoundVariable, const std::string& name)
		: Component(name),
		mFrameSprite(frameTexture), mInsideSprite(insideTexture),
		mGetBoundVariable(boundVariableGetter),
		mMaxBoundVariable(static_cast<float>(maxBoundVariable))
	{
		static_assert(std::is_arithmetic_v<BoundType>, "Bar needs a numeric variable");
		assert(maxBoundVariable != 0 && "Max value of the bound variable cannot be 0");

		mInsideSprite.setPosition(mFrameSprite.getPosition() + mInsideOffset);
	}

	template<typename BoundType>
	Bar::Bar(const TextureManager& textureManager, const std::function<float()> boundVariableGetter, const BoundType maxBoundVariable, const std::string& name)
		: Bar(textureManager.get(TextureID::HealthBarFrame),
			textureManager.get(TextureID::HealthBarInside),
			boundVariableGetter, maxBoundVariable, name)
	{}
}