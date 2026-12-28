#pragma once

#include "Constants.h"
#include "SceneNode.h"
#include "AnimationComponent.h"

#include <optional>
#include <string>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					ENTITY ABSTRACT CLASS
*===============================================================
*/

class Entity : public SceneNode
{
public:
	enum class PawnType
	{
		Player,
		Enemy,
	};

	Entity(
		const sf::Texture& texture, 
		sf::Vector2i frameSize, 
		sf::FloatRect hitbox,
		const std::string& name = DEFAULT_STRING.data()
	);

	virtual ~Entity() = default;

	// Returns this entity's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const override;

	// Returns the bounding box from before the entity moved in this game tick, in world coordinates.
	// Returns the current one if the entity hasn't been updated yet.
	virtual sf::FloatRect getLastCollisionBounds() const override;

	// Returns entity's hitbox in local coordinates.
	sf::FloatRect getHitbox() const;

	// Returns entity's ground probe in world coordinates.
	sf::FloatRect getGroundProbe() const;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g.: If A hits B with its left side, A.onCollision(...) receives left.
	// 
	// For every entity, if this function gets overridden, Entity::onCollision(...) must be called.
	// If entity collides with an object that is blocks, entity is pushed by push in the normal 
	// direction of the collision side. Push must be non-negative as direction is handled in function.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f) override;

	// Sets whether the entity is grounded, from its ground probe and the given floors. Called after collision resolution.
	void updateGrounded(const std::vector<SceneNode*>& floors);

	// Returns the center of the entity's hitbox in world coordinates.
	sf::Vector2f getWorldCenter() const;

	// Returns the center of the texture rect.
	sf::Vector2f getFrameCenter() const;

protected:

	// Returns the transform of the sprite relative to the entity. 
	sf::Transform getSpriteTransform() const;

	// Sets the origin of the sprite, in local coordinates. The entity's position is where the origin is drawn.
	void setSpriteOrigin(sf::Vector2f origin);

	// Changes the hitbox, in local coordinates. The sprite's origin stays where the constructor's hitbox put it.
	void setHitbox(sf::FloatRect hitbox);

public:

	/*=======================================================
	*					PHYSICS
	=======================================================*/
	
	// Returns true if entity is grounded.
	bool isGrounded() const;
	// Returns true if entity is moving.
	bool isMoving() const;

	float getAirAccelerationFactor() const;
	void setAirAccelerationFactor(float factor);

private:

	// Updates the physics of entities at every game tick.
	void updatePhysics(sf::Time dt);
	// Clamps the horizontal velocity with the movement speed by default.
	// Override it for additional functionality.
	virtual void limitPhysics();

	/*=========================================================
	*						ANIMATIONS
	=========================================================*/

public:

	// Sets the color of the entity sprite.
	void setColor(sf::Color color);

	// Hides the sprite row by row over the duration, from the feet up. Sets invisible to true after the last row.
	void disappear(sf::Time duration);

	// Shows the sprite row by row over the duration, from the head down. Sets invisible to false.
	void appear(sf::Time duration);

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

	// Returns the ID of the animation clip. Enter the ID type as the template argument.
	template <typename AnimID>
	AnimID getAnimationClip() const;

	// Returns the index of the current animation frame. 
	int getCurrentFrameIndex() const;

protected:

	// Sets the direction entity is faced towards. The facing direction must be either +1 or -1. 
	// Any non-zero value entered is allowed as the function will only copy its sign.
	void setFacingDirection(float direction);

	// Changes the sign of facing direction;
	void flipFacing();

	// Plays the animation of the corresponding id.
	template <typename AnimID>
	void playAnimation(AnimID id, bool resetIfSame = false);

	// Adds the animation clip of the corresponding id.
	template <typename AnimID>
	void addAnimationClip(AnimID id, const AnimationClip& clip, bool playNow = false);

private:

	// Returns true if the ground probe overlaps the top row of the node and the node blocks the entity.
	bool checkGroundProbe(const SceneNode& other) const;

	// Updates the shown part of the sprite while disappearing or appearing.
	void updateShownPart(sf::Time dt);

	// Applies the facing direction of the entity by changing the sign of its sprite's scale's x value. 
	// Early returns if flipToFacing is false.
	virtual void applyFacing();

	// This function is responsible for handling what animation to play for every game tick.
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

	// Velocity of the entity.
	sf::Vector2f velocity;
	// Acceleration of the entity.
	sf::Vector2f acceleration;
	
	struct Properties { 
		// Determines if the physics will be implemented.
		bool physicsEnabled = true;
		// Determines if the entity will be affected by gravity.
		bool gravityEnabled = true;
		// Determines if the entity direction should flip depending on the facing direction.
		bool flipToFacing = true;

		float jumpingSpeed = DEFAULT_ENTITY_JUMPING_SPEED;	// This value is positive, regardless of the axis.
		
		float maxMovementSpeed = DEFAULT_ENTITY_MAX_MOVEMENT_SPEED;
		float maxTerminalSpeed = DEFAULT_ENTITY_MAX_TERMINAL_SPEED;  // a.k.a. max falling speed.

		// The friction that affects grounded entities' velocity on the horizontal axis, when friction is enabled.
		float groundDeceleration = DEFAULT_ENTITY_GROUND_DECELERATION;
		// The friction that affects airborne entities' velocity on the horizontal axis, when friction is enabled.
		float airDeceleration = DEFAULT_ENTITY_AIR_DECELERATION;
	};

	Properties properties;

	// Draws the hitbox in green behind the sprite. For debugging.
	bool drawHitbox = false;
	// Stops the entity from being drawn. The debug boxes are still drawn if they are on.
	bool invisible = false;

private:
	// Sprite of the entity
	sf::Sprite mSprite;
	// Hitbox of the entity.
	sf::FloatRect mHitbox;
	// The bounding box before the last movement. Empty until the first update.
	std::optional<sf::FloatRect> mLastCollisionBounds;
	// Animation component that allows the animations for entities.
	AnimationComponent mAnimationComp;

	// Acceleration is multiplied by this value while entity is in air.
	float mAirAccelerationFactor = DEFAULT_ENTITY_AIR_ACCELERATION_FACTOR;

	// Set this value for every derived class. Entity is not responsible for setting it.
	// This value can only be either 1.f or -1.f.
	float mFacingDirection = 1.f;

	bool mGrounded = false;

	// The part of the hitbox's height that the sprite is shown for, from the top. Between 0 and 1.
	float mShownPart = 1.f;
	// How much mShownPart changes in a second. Negative while disappearing, positive while appearing, zero otherwise.
	float mShownPartSpeed = 0.f;
};

template<typename AnimID>
inline AnimID Entity::getAnimationClip() const
{
	return mAnimationComp.getCurrentClipID<AnimID>();
}

template<typename AnimID>
inline void Entity::playAnimation(AnimID id, bool resetIfSame)
{
	mAnimationComp.play(id, resetIfSame);
	mSprite.setTextureRect(mAnimationComp.getCurrentFrameRect());
	applyFacing();
}

template<typename AnimID>
inline void Entity::addAnimationClip(AnimID id, const AnimationClip& clip, bool playNow)
{
	mAnimationComp.addClip(id, clip, playNow);
	if(playNow)
		mSprite.setTextureRect(mAnimationComp.getCurrentFrameRect());
	applyFacing();
}
