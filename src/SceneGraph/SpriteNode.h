#pragma once

#include "SceneNode.h"
#include "Constants.h"

#include <string>

#include <SFML/Graphics.hpp>

// TODO(Bedirhan): Derive an AnimatedSpriteNode class.
// It will have an animation component, which will be public.
// It will have its collision group assigned to Animation.

/*
*===============================================================
*					SPRITE NODE CLASS
*===============================================================
*/

// A scene node that draws a sprite.
// It is used for anything that is mostly displayed (backgrounds, platforms, decorations, etc.).
// The node does not own the texture, so the texture must outlive the node
// (the resource manager keeps it alive for the whole game).
// Collision is optional and off by default: enable it for solid objects like platforms.

class SpriteNode : public SceneNode
{
public:
	// Uses the whole texture.
	explicit SpriteNode(const sf::Texture& texture, bool collisionEnabled = false, const std::string & name = DEFAULT_STRING.data());
	
	// Uses only the selected rectangle of the texture (e.g. one frame of a sprite sheet).
	SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect, bool collisionEnabled = false, const std::string& name = DEFAULT_STRING.data());
	
	// Changes the displayed texture rectangle; animation frame rectangles can be passed here.
	void setTextureRect(const sf::IntRect& textureRect);

	// Changes the color of the sprite node.
	void setColor(sf::Color color);

	// Returns this sprite node's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const override;

private:
	// Called by SceneNode when drawing the scene graph.
	void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

	sf::Sprite mSprite;
};
