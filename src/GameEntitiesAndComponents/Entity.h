#pragma once

#include "SceneNode.h"
#include "AnimationComponent.h"

/*
*===============================================================
*					ENTITY ABSTRACT CLASS
*===============================================================
*/

// TODO(Moustafa): Create a Projectile class inherited from the entity. 
// Its acceleration is going to be 0. Pick a default speed for it which will be constant in its lifetime.
// Its gravity will be disabled, properties.maxMovementSpeed should be chosen equal to whichever constant speed picked. Its 
// movement direction should be towards either +x or -x direction, direction is going to be taken from 
// the object that created the projectile with getFacingDirection().
//
// It should have a mark that sets its for removal, that should be set true on collision with anything.
// 
// The projectile is going to be created by ProjectileComponents. It is going to store the type that 
// created it, and that type is going to be given to it by its constructor. Because only pawns will have
// projectile components, you can add this feature later on.
//
// Test it after creating the projectile. For testing, you can choose a free asset either for definite
// use or temporary use. Make sure its license allows its use, and credit it regardless of the license 
// in README.md. If you use a single-frame texture, make sure you add it as a single-frame clip and play it.

class Entity : public SceneNode
{
public:
	Entity(const sf::Texture& texture, sf::Vector2i frameSize, const std::string& name = "default");
	virtual ~Entity() = default;

	virtual sf::FloatRect getCollisionBounds() const override;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g: If A hits B with its left side, A.onCollision(...) recieves left.
	// 
	// For every entity, if this function gets overriden, Entity::onCollision(...) must be called.
	virtual void onCollision(const SceneNode& other, CollisionSide side);

	// Returns the center of the texture rect.
	sf::Vector2f getFrameCenter() const;

	/*=======================================================
	*					PHYSICS
	=======================================================*/

	// Sets the movement direction as the argument after normalizing it.
	// Changes the velocity's direction to the new direction, while preserving its length.
	void setMovementDirection(sf::Vector2f dir);
	// Sets the velocity and sets the direction as velocity's normalized form.
	void setVelocity(sf::Vector2f vel);

	sf::Vector2f getMovementDirection() const;
	float getFacingDirection() const;
	sf::Vector2f getVelocity() const;
	
	bool isGrounded() const;
	bool isMoving() const;

	void handleEntityPhysics(sf::Time dt);
	// Clamps the horizontal velocity with the movement speed by default.
	// Override it for additional functionality. maxRunningSpeed property can be used in properties for clamping velocity while running.
	virtual void clampEntityPhysics();

	/*=========================================================
	*						ANIMATIONS
	=========================================================*/

	// Pauses the animation.
	void pauseAnimation();

	// Resumes the animation.
	void resumeAnimation();

	// Returns true if animation is paused, false otherwise.
	bool isAnimationPaused() const;

	bool isAnimationFinished() const;

protected:

	template <typename AnimID>
	void playAnimation(AnimID id, bool resetIfSame = false);

	template <typename AnimID>
	void addAnimationClip(AnimID id, const AnimationClip& clip, bool play = false);

private:

	virtual void handleFacing();

	// This function is responsible of handling what animation to play for 
	virtual void handleAnimationCases() = 0;

public:

	/*========================================================
	*					SCENE NODE OVERRIDES
	=========================================================*/

	// Updates the entity.
	virtual void updateCurrent(sf::Time dt) override;

	// Draws the entity
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	// Name of the entity.
	std::string name;
	// Acceleration of the entity.
	sf::Vector2f acceleration;
	
	struct Properties { 
		// Determines if the entity can "run".
		bool runningEnabled = true;
		// Determines if the entity has collision.
		bool collisionEnabled = true;
		// Determines if the physics will be implemented.
		bool physicsEnabled = true;
		// Determines if the entity will be affected by gravity.
		bool gravityEnabled = true;
		// Determines if the entity's velocity will be affected by friction.
		bool frictionEnabled = true;

		float maxMovementSpeed = 1000;
		float maxRunningSpeed = 1000;
		float maxJumpingSpeed = 750;	// This value is positive, regardless of the axis.
		float maxTerminalSpeed = 1000;  // a.k.a. max falling speed.
	};

	Properties properties;

private:

	sf::Sprite mSprite;

	AnimationComponent mAnimationComp;

	sf::Vector2f mMoveDirection;
	sf::Vector2f mVelocity;

	// This value can only be either 1.f or -1.f.
	float mFacingDirection = 1.f;

	bool mGrounded	= false;
	bool mMoving	= false;
	bool mRunning	= false;
};

// AnimID's that can be used are: Idle, Running, Attack1
class TestEntity : public Entity
{
public:
	TestEntity(const sf::Texture& texture, sf::Vector2i frameSize);

	virtual void updateCurrent(sf::Time dt) override;

private:
	virtual void handleAnimationCases() override;

	enum class State
	{
		Default,
		Attacking
	};

	State state = State::Default;
};

enum class TestAnimID
{
	Idle,
	Running,
	Attack1
};

template<typename AnimID>
inline void Entity::playAnimation(AnimID id, bool resetIfSame)
{
	mAnimationComp.play(id, resetIfSame);
}

template<typename AnimID>
inline void Entity::addAnimationClip(AnimID id, const AnimationClip& clip, bool play)
{
	mAnimationComp.addClip(id, clip, play);
}
