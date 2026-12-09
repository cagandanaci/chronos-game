#include "Entity.h"

Entity::Entity(const sf::Texture& texture, sf::Vector2i frameSize, const std::string& name)
	: name(name), 
	mSprite(texture),
	mAnimationComp(frameSize)
{
	// Handling facing direction of sprite
	mSprite.setOrigin(sf::Vector2f(frameSize) / 2.f);
}

sf::FloatRect Entity::getCollisionBounds() const
{
	return getWorldTransform().transformRect(mSprite.getGlobalBounds());
}

void Entity::onCollision(const sf::FloatRect otherBounds, CollisionSide side)
{
	if (side == CollisionSide::Bottom)
		mGrounded = true;
}

sf::Vector2f Entity::getFrameCenter() const
{
	return sf::Vector2f(mSprite.getTextureRect().size) / 2.f;
}

void Entity::setMovementDirection(sf::Vector2f dir)
{
	// Assign the new moving direction.
	if(dir != sf::Vector2f())
		dir = dir.normalized();
	mMoveDirection = dir;
	
	// Check if sprite is facing right, only when direction.x isn't zero.
	if (dir.x != 0.f)
	{
		mFacingDirection = (dir.x > 0.f) ? 1.f : -1.f;
	}

	// Change the direction of velocity while keeping its length. Don't change it if the velocity direction is already the same.
	if (mVelocity == sf::Vector2f())
		return;

	if (mVelocity.normalized() != dir)
		mVelocity = dir * mVelocity.length();
}

void Entity::setVelocity(sf::Vector2f vel)
{
	mVelocity = vel;
	setMovementDirection(vel);
}

sf::Vector2f Entity::getMovementDirection() const
{
	return mMoveDirection;
}

float Entity::getFacingDirection() const
{
	return mFacingDirection;
}

sf::Vector2f Entity::getVelocity() const
{
	return mVelocity;
}

bool Entity::isGrounded() const
{
	return mGrounded;
}

bool Entity::isMoving() const
{
	return mMoving;
}

void Entity::handleEntityPhysics(sf::Time dt)
{
	float deltaTime = dt.asSeconds();

	mVelocity += acceleration * deltaTime;

	if (properties.gravityEnabled && !mGrounded)
		mVelocity.y += GRAVITY * deltaTime;

	if (acceleration.y == 0 && mGrounded)
		mVelocity.y = 0;

	move(mVelocity * deltaTime);

	// Friction applies only when nothing pushes in the movement direction.
	if (properties.frictionEnabled && mGrounded && mVelocity.x * acceleration.x <= 0)
	{ 
		float deltaV = GROUND_FRICTION * deltaTime;
		deltaV = std::copysign(deltaV, mVelocity.x);

		// The ternary operator ensures that mVelocity.x doesn't change direction due to friction.
		mVelocity.x -= std::abs(mVelocity.x) > std::abs(deltaV) ? deltaV : mVelocity.x;
	}

	if (properties.dragEnabled)
		acceleration.x *= DRAG;

	mGrounded = false;
}

void Entity::clampEntityPhysics()
{
	const float accX = std::abs(acceleration.x);
	const float	accY = std::abs(acceleration.y);
	const float	velY = std::abs(mVelocity.y);

	if (accX < MIN_ACCELERATION.x)
		acceleration.x = 0;

	if (accY < MIN_ACCELERATION.y)
		acceleration.y = 0;

	if (!properties.gravityEnabled && velY < MIN_VELOCITY.y)
		setVelocity({ mVelocity.x, 0 });
	
	mVelocity.x = std::clamp(
		mVelocity.x,
		-properties.maxMovementSpeed,
		properties.maxMovementSpeed
	);

	mVelocity.y = std::clamp(
		mVelocity.y,
		-properties.maxJumpingSpeed,
		properties.maxTerminalSpeed
	);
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

void Entity::updateCurrent(sf::Time dt)
{
	// Physics handling
	if (properties.physicsEnabled)
	{
		handleEntityPhysics(dt);

		clampEntityPhysics();
	}
	else
	{
		setVelocity(sf::Vector2f());

		acceleration = sf::Vector2f();
	}

	// Playing animations

	handleFacing();
	handleAnimationCases();
	sf::IntRect textureRect = mAnimationComp.update(dt);
	mSprite.setTextureRect(textureRect);
}

void Entity::drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(mSprite, states);
}

void Entity::handleFacing()
{
	sf::Vector2f scale = mSprite.getScale();
	scale.x = std::copysign(scale.x, mFacingDirection);
	mSprite.setScale(scale);
}

// TEST ENTITY FUNCTIONS

TestEntity::TestEntity(const sf::Texture& texture, sf::Vector2i frameSize)
	: Entity(texture, frameSize)
{
	addAnimationClip(TestAnimID::Idle, AnimationClip(0, 8, sf::seconds(0.2f)), true);
	addAnimationClip(TestAnimID::Running, AnimationClip(1, 8, sf::seconds(0.1f)));
	addAnimationClip(TestAnimID::Attack1, AnimationClip(8, 7, sf::seconds(0.05f), false));
}

void TestEntity::updateCurrent(sf::Time dt)
{
	Entity::updateCurrent(dt);

	// This is only for testing because room collisions haven't been impelemented yet.
	onCollision(sf::FloatRect(), CollisionSide::Bottom);
}

void TestEntity::handleAnimationCases()
{
	// Looping animations
	if (state == State::Default)
	{
		if (getVelocity() != sf::Vector2f())
			playAnimation(TestAnimID::Running);
		else
			playAnimation(TestAnimID::Idle);
	}

	// Non-Looping animations
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space))
	{
		playAnimation(TestAnimID::Attack1);
		state = State::Attacking;
		std::cout << "Pressed Space" << std::endl;
	}

	if (state == State::Attacking && isAnimationFinished())
	{
		state = State::Default;
	}
}