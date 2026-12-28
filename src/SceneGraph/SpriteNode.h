#pragma once

#include "SceneNode.h"
#include "AnimationComponent.h"
#include "Constants.h"

#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					SPRITE NODE CLASS
*===============================================================
*/

// A scene node that draws a sprite.
// It is used for anything that is mostly displayed (backgrounds, platforms, decorations, etc.).
// The node does not own the texture, so the texture must outlive the node
// (the resource manager keeps it alive for the whole game).
// Default nodes ignore collisions.

class SpriteNode : public SceneNode
{
public:
	// Uses the whole texture.
	explicit SpriteNode(const sf::Texture& texture,
		CollisionGroup group = CollisionGroup::DefaultNode, const std::string& name = DEFAULT_STRING.data());

	// Uses only the selected rectangle of the texture (e.g. one frame of a sprite sheet).
	SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect,
		CollisionGroup group = CollisionGroup::DefaultNode, const std::string& name = DEFAULT_STRING.data());

	// Changes the displayed texture rectangle; animation frame rectangles can be passed here.
	void setTextureRect(const sf::IntRect& textureRect);

	// Changes the color of the sprite node.
	void setColor(sf::Color color);

	// Changes the hitbox, in frame pixels. The whole sprite is the hitbox by default.
	void setHitbox(const sf::FloatRect& hitbox);

	// Returns this sprite node's hitbox in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const override;

private:
	// Called by SceneNode when drawing the scene graph.
	void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

	sf::Sprite mSprite;
	std::optional<sf::FloatRect> mHitbox;
};

class AnimatedSpriteNode : public SpriteNode
{
public:
	AnimatedSpriteNode(const sf::Texture& texture, sf::Vector2i frameSize,
		CollisionGroup group = CollisionGroup::Animation, const std::string& name = DEFAULT_STRING.data());

	// Start a clip before the first update.
	AnimationComponent animationComp;

private:
	void updateCurrent(sf::Time dt) override;
};
