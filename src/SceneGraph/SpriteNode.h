#pragma once

#include "SceneNode.h"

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
	explicit SpriteNode(const sf::Texture& texture, bool collisionEnabled = false);
	
	// Uses only the selected rectangle of the texture (e.g. one frame of a sprite sheet).
	SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect, bool collisionEnabled = false);
	
	// Changes the displayed texture rectangle; animation frame rectangles can be passed here.
	void setTextureRect(const sf::IntRect& textureRect);

	// Returns this sprite's bounding box in world coordinates.
	sf::FloatRect getCollisionBounds() const;
	
	// Returns the overlapping rectangle, or std::nullopt if collision is disabled or bounds do not overlap.
	std::optional<sf::FloatRect> getOverlap(const SpriteNode& other) const;

	// Returns true only when both nodes have collision enabled and their bounds overlap.
	bool collidesWith(const SpriteNode& other) const;

	// Determines if the entity has collision
	bool mCollisionEnabled = false;
private:
	// Called by SceneNode when drawing the scene graph.
	void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

	sf::Sprite mSprite;
};
