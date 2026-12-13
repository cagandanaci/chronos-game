#include "SpriteNode.h"

SpriteNode::SpriteNode(const sf::Texture& texture, bool collisionEnabled)
	: mSprite(texture)
{
	collisionType = collisionEnabled ? CollisionType::Block : CollisionType::NoCollision;
}

SpriteNode::SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect, bool collisionEnabled)
	: mSprite(texture, textureRect)
{
	collisionType = collisionEnabled ? CollisionType::Block : CollisionType::NoCollision;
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
