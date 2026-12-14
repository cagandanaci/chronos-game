#include "SpriteNode.h"

SpriteNode::SpriteNode(const sf::Texture& texture, bool collisionEnabled, const std::string& name)
	: SceneNode(name), mSprite(texture)
{
	mCollisionGroup = collisionEnabled ? CollisionGroup::Platform : CollisionGroup::DefaultNode;
}

SpriteNode::SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect, bool collisionEnabled, const std::string& name)
	: SceneNode(name), mSprite(texture, textureRect)
{
	mCollisionGroup = collisionEnabled ? CollisionGroup::Platform : CollisionGroup::DefaultNode;
}

void SpriteNode::setTextureRect(const sf::IntRect& textureRect)
{
	mSprite.setTextureRect(textureRect);
}

void SpriteNode::setColor(sf::Color color)
{
	mSprite.setColor(color);
}

sf::FloatRect SpriteNode::getCollisionBounds() const
{
	return getWorldTransform().transformRect(mSprite.getGlobalBounds());
}

void SpriteNode::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mSprite, states);
}
