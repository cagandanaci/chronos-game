#include "SpriteNode.h"

SpriteNode::SpriteNode(const sf::Texture& texture, CollisionGroup group, const std::string& name)
	: SceneNode(name), mSprite(texture)
{
	collisionGroup = group;
}

SpriteNode::SpriteNode(const sf::Texture& texture, const sf::IntRect& textureRect, CollisionGroup group, const std::string& name)
	: SceneNode(name), mSprite(texture, textureRect)
{
	collisionGroup = group;
}

void SpriteNode::setTextureRect(const sf::IntRect& textureRect)
{
	mSprite.setTextureRect(textureRect);
}

void SpriteNode::setColor(sf::Color color)
{
	mSprite.setColor(color);
}

void SpriteNode::setHitbox(const sf::FloatRect& hitbox)
{
	mHitbox = hitbox;
}

sf::FloatRect SpriteNode::getCollisionBounds() const
{
	return getWorldTransform().transformRect(mHitbox.value_or(mSprite.getGlobalBounds()));
}

void SpriteNode::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mSprite, states);
}

AnimatedSpriteNode::AnimatedSpriteNode(const sf::Texture& texture, sf::Vector2i frameSize,
	CollisionGroup group, const std::string& name)
	: SpriteNode(texture, sf::IntRect({ 0, 0 }, frameSize), group, name),
	animationComp(frameSize)
{
}

void AnimatedSpriteNode::updateCurrent(sf::Time dt)
{
	setTextureRect(animationComp.update(dt));
}
