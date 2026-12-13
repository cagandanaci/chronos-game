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
	// Default hitbox is a float rect with position 0, 0 and the size of the frame size.
	Entity(
		const sf::Texture& texture, 
		sf::Vector2i frameSize, 
		sf::FloatRect hitbox,
		const std::string& name = "default"
	);

	virtual ~Entity() = default;

	// Returns this entity's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const override;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g: If A hits B with its left side, A.onCollision(...) receives left.
	// 
	// For every entity, if this function gets overridden, Entity::onCollision(...) must be called.
	virtual void onCollision(const SceneNode& other, CollisionSide side);

	// Returns the center of the texture rect.
	sf::Vector2f getFrameCenter() const;

	/*=======================================================
	*					PHYSICS
	=======================================================*/
	
	// Returns true if entity is grounded.
	bool isGrounded() const;
	// Returns true if entity is moving.
	bool isMoving() const;
	
private:

	// Updates the physics of entities at every game tick.
	void updatePhysics(sf::Time dt);
	// Clamps the horizontal velocity with the movement speed by default.
	// Override it for additional functionality. maxRunningSpeed property can be used in properties for clamping velocity while running.
	virtual void limitPhysics();

	/*=========================================================
	*						ANIMATIONS
	=========================================================*/

public:

	// Returns the facing direction. +1 is right, -1 is left.
	float getFacingDirection() const;

	// Pauses the animation.
	void pauseAnimation();

	// Resumes the animation.
	void resumeAnimation();

	// Returns true if animation is paused, false otherwise.
	bool isAnimationPaused() const;

	// Returns true if the non-looping animation being played finished.
	bool isAnimationFinished() const;

	// Returns true if the animation is looping.
	bool isAnimationLooping() const;

protected:

	// Sets the direction entity is faced towards. The facing direction must be either +1 or -1. 
	// Any non-zero value entered is allowed as the function will only copy its sign.
	void setFacingDirection(float direction);

	// Plays the animation of the corresponding id.
	template <typename AnimID>
	void playAnimation(AnimID id, bool resetIfSame = false);

	// Adds the animation clip of the corresponding id.
	template <typename AnimID>
	void addAnimationClip(AnimID id, const AnimationClip& clip, bool playNow = false);

private:

	// Applies the facing direction of the entity by changing the sign of its sprite's scale's x value. 
	// Early returns if flipToFacing is false.
	virtual void applyFacing();

	// This function is responsible for handling what animation to play for 
	virtual void updateAnimations() = 0;

public:

	/*========================================================
	*					SCENE NODE OVERRIDES
	=========================================================*/

	// Updates the entity.
	virtual void updateCurrent(sf::Time dt) override;

	// Draws the entity. It doesn't need to be overridden unless the derived entity has its own drawable member.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const override;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	// Name of the entity.
	std::string name;
	// Velocity of the entity.
	sf::Vector2f velocity;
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
		// Determines if the entity direction should flip depending on the facing direction.
		bool flipToFacing = true;

		float jumpingSpeed = 1125;	// This value is positive, regardless of the axis.
		
		float maxMovementSpeed = 1000;
		float maxRunningSpeed = 1000;
		float maxTerminalSpeed = 1000;  // a.k.a. max falling speed.

		// The friction that affects grounded entities' velocity on the horizontal axis, when friction is enabled.
		float groundDeceleration = 4800.f;
		// The friction that affects airborne entities' velocity on the horizontal axis, when friction is enabled.
		float airDeceleration = 2400.f;
	};

	Properties properties;

private:
	// Sprite of the entity
	sf::Sprite mSprite;
	// Hitbox of the entity. It is defaulted to the frame size of the entity.
	sf::FloatRect mHitbox;
	// Animation component that allows the animations for entities.
	AnimationComponent mAnimationComp;

	// Set this value for every derived class. Entity is not responsible for setting it.
	// This value can only be either 1.f or -1.f.
	float mFacingDirection = 1.f;

	bool mGrounded	= false;
	bool mMoving	= false;
	bool mRunning	= false;
};

template<typename AnimID>
inline void Entity::playAnimation(AnimID id, bool resetIfSame)
{
	mAnimationComp.play(id, resetIfSame);
}

template<typename AnimID>
inline void Entity::addAnimationClip(AnimID id, const AnimationClip& clip, bool playNow)
{
	mAnimationComp.addClip(id, clip, playNow);
}
