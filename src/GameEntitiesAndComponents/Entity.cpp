#include "Entity.h"

#include <algorithm>
#include <cassert>
#include <cmath>
#include <optional>

Entity::Entity(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox, const std::string& name)
	: SceneNode(name), 
	mSprite(texture),
	mHitbox(hitbox),
	mAnimationComp(frameSize)
{
	mSprite.setOrigin({
		hitbox.position.x + hitbox.size.x / 2.f,
		hitbox.position.y + hitbox.size.y / 2.f
	});
}

sf::FloatRect Entity::getCollisionBounds() const
{
	 sf::Transform transform = getWorldTransform();
	 transform *= mSprite.getTransform();
	 return transform.transformRect(mHitbox);
}

sf::FloatRect Entity::getHitbox() const
{
	return mHitbox;
}

sf::FloatRect Entity::getGroundProbe() const
{
	const sf::FloatRect probe({ mHitbox.position.x, mHitbox.position.y + mHitbox.size.y }, { mHitbox.size.x, 1.f });

	sf::Transform transform = getWorldTransform();
	transform *= mSprite.getTransform();
	return transform.transformRect(probe);
}

void Entity::setHitbox(sf::FloatRect hitbox)
{
	mHitbox = hitbox;
}

void Entity::onCollision(SceneNode& other, CollisionSide side)
{
	if (getCollisionTypeWith(other) == CollisionType::Block)
	{
		// Collision Resolution
		std::optional overlap = getCollisionBounds().findIntersection(other.getCollisionBounds());
		switch (side)
		{
		case CollisionSide::Top:
			move({ 0, overlap->size.y });
			if(velocity.y < 0)
				velocity.y = 0;
			break;

		case CollisionSide::Bottom:
			move({ 0, -overlap->size.y });
			if(velocity.y > 0)
				velocity.y = 0;
			break;

		case CollisionSide::Left:
			move({ overlap->size.x, 0 });
			if (velocity.x < 0)
				velocity.x = 0;
			break;

		case CollisionSide::Right:
			move({ -overlap->size.x, 0 });
			if (velocity.x > 0)
				velocity.x = 0;
			break;
		}
	}
}

void Entity::updateGrounded(const std::vector<SceneNode*>& floors)
{
	mGrounded = false;

	// No grounded check should be done if entity is moving upwards.
	if (velocity.y < 0.f)
		return;

	for (const SceneNode* floor : floors)
	{
		if (checkGroundProbe(*floor))
		{
			mGrounded = true;
			return;
		}
	}
}

bool Entity::checkGroundProbe(const SceneNode& other) const
{
	return getCollisionTypeWith(other) == CollisionType::Block 
		&& getGroundProbe().findIntersection(other.getCollisionBounds()).has_value();
}

sf::Vector2f Entity::getFrameCenter() const
{
	return sf::Vector2f(mSprite.getTextureRect().size) / 2.f;
}

sf::Transform Entity::getSpriteTransform() const
{
	return mSprite.getTransform();
}

void Entity::setColor(sf::Color color)
{
	mSprite.setColor(color);
}

float Entity::getFacingDirection() const
{
	return mFacingDirection;
}

bool Entity::isGrounded() const
{
	return mGrounded;
}

bool Entity::isMoving() const
{
	return mMoving;
}

void Entity::updatePhysics(sf::Time dt)
{
	float deltaTime = dt.asSeconds();

	sf::Vector2f deltaVelByAcc = acceleration * deltaTime * (isGrounded() ? 1.f : mAirAccelerationFactor);

	if (velocity.x * deltaVelByAcc.x >= 0)
	{
		float limitX = properties.runningEnabled ? properties.maxRunningSpeed : properties.maxMovementSpeed;
	
		float maxDelta = limitX - std::abs(velocity.x);
		maxDelta = maxDelta < 0 ? 0 : maxDelta;

		deltaVelByAcc.x = (maxDelta < std::abs(deltaVelByAcc.x)) ? std::copysign(maxDelta, velocity.x) : deltaVelByAcc.x;
	}

	velocity += deltaVelByAcc;

	if (properties.gravityEnabled && !mGrounded)
		velocity.y += GRAVITY * deltaTime;

	move(velocity * deltaTime);

	// Friction applies only when nothing pushes in the movement direction.
	if (velocity.x * acceleration.x <= 0)
	{ 
		float deltaVelByDec;

		if (mGrounded)
			deltaVelByDec = properties.groundDeceleration * deltaTime;
		else
			deltaVelByDec = properties.airDeceleration * deltaTime;

		deltaVelByDec = std::copysign(deltaVelByDec, velocity.x);

		// The ternary operator ensures that mVelocity.x doesn't change direction due to friction.
		velocity.x -= std::abs(velocity.x) > std::abs(deltaVelByDec) ? deltaVelByDec : velocity.x;
	}
}

void Entity::limitPhysics()
{
	const float accX = std::abs(acceleration.x);
	const float	accY = std::abs(acceleration.y);
	const float	velY = std::abs(velocity.y);

	if (accX < MIN_ACCELERATION.x)
		acceleration.x = 0;

	if (accY < MIN_ACCELERATION.y)
		acceleration.y = 0;

	if (!properties.gravityEnabled && velY < MIN_VELOCITY.y)
		velocity.y = 0;

	if(velocity.y >= 0)
		velocity.y = std::clamp(
			velocity.y,
			0.f,
			properties.maxTerminalSpeed
		);
}

float Entity::getAirAccelerationFactor() const
{
	return mAirAccelerationFactor;
}

void Entity::setAirAccelerationFactor(float factor)
{
	assert(factor > 0.f && "Air Acceleration Factor must be positive.");
	mAirAccelerationFactor = factor;
}

void Entity::pauseAnimation()
{
	mAnimationComp.pause();
}

void Entity::resumeAnimation()
{
	mAnimationComp.resume();
}

bool Entity::isAnimationPaused() const
{
	return mAnimationComp.isPaused();
}

bool Entity::isAnimationFinished() const
{
	return mAnimationComp.isFinished();
}

bool Entity::isAnimationLooping() const
{
	return mAnimationComp.isLooping();
}

int Entity::getCurrentFrameIndex() const
{
	return mAnimationComp.getCurrentFrameIndex();
}

void Entity::setFacingDirection(float direction)
{
	assert(direction != 0 && "Facing direction can't be set to zero.");
	mFacingDirection = std::copysign(mFacingDirection, direction);
}

void Entity::flipFacing()
{
	mFacingDirection *= -1;
}

void Entity::updateCurrent(sf::Time dt)
{
	// Physics handling
	if (properties.physicsEnabled)
	{
		updatePhysics(dt);

		limitPhysics();
	}
	else
	{
		velocity = sf::Vector2f();

		acceleration = sf::Vector2f();
	}

	// Playing animations
	applyFacing();
	updateAnimations();
	sf::IntRect textureRect = mAnimationComp.update(dt);
	mSprite.setTextureRect(textureRect);
}

void Entity::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	if (drawHitbox)
	{
		sf::RectangleShape hitboxShape(mHitbox.size);
		hitboxShape.setPosition(mHitbox.position);
		hitboxShape.setFillColor(sf::Color(0, 255, 0, 120));

		// The hitbox is in the sprite's local space.
		sf::RenderStates boxStates = states;
		boxStates.transform *= mSprite.getTransform();
		target.draw(hitboxShape, boxStates);
	}

	target.draw(mSprite, states);
}

void Entity::applyFacing()
{
	if (!properties.flipToFacing)
		return;

	sf::Vector2f scale = mSprite.getScale();
	scale.x = std::copysign(scale.x, mFacingDirection);
	mSprite.setScale(scale);
}
