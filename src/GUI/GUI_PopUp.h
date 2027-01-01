#pragma once

#include "GUI_Container.h"
#include "ResourceManager.h"
#include "Constants.h"

#include <string>

#include <SFML/Graphics.hpp>

namespace GUI
{
	// A container with a panel behind its children. The center of the panel is the origin of the pop-up,
	// so the children are positioned relative to the center.
	//
	// The owner of the pop-up should only update it and send the events to it while it's open, so that
	// the components behind it are blocked. It should destroy the pop-up once isClosed returns true.
	class PopUp : public Container
	{
	public:
		// panelRect is the part of the texture with the panel. It's split into 9 pieces, so its borders don't get stretched.
		PopUp(const sf::Texture& texture, const sf::IntRect& panelRect, const std::string& name = DEFAULT_STRING.data());
		// Uses the default panel.
		PopUp(const TextureManager& textureManager, const std::string& name = DEFAULT_STRING.data());
		virtual ~PopUp() = default;

		// Hides the setScale functions of sf::Transformable, so the pop-up can't be stretched.
		void setScale(float scale);

		// Only marks the pop-up as closed, so it's safe to call from the callbacks of its own buttons.
		void close();
		bool isClosed() const;

		// Closes the pop-up if cancel is pressed.
		void update(sf::Time dt) override;
		virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

	private:
		void buildPanel(const sf::IntRect& panelRect);

		const sf::Texture& mTexture;
		sf::VertexArray mPanel{ sf::PrimitiveType::Triangles };
		bool mClosed = false;
	};
}
