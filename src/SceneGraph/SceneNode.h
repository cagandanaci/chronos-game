#pragma once

#include "Constants.h"

#include <memory>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					SCENE NODE CLASS 
*===============================================================
*/

enum class CollisionSide
{
	Top,
	Bottom,
	Left,
	Right
};

class SceneNode : public sf::Transformable, public sf::Drawable
{
public:
	using Ptr = std::unique_ptr<SceneNode>;
	enum class CollisionGroup { Player, Enemy, Boss, DeadPawn, GodMode, WorldStatic, PlayerProjectile, EnemyProjectile, Platform, Upgrade, Animation, DetectionZone, KillZone, DefaultNode };
	enum class CollisionType { NoCollision, Block, Overlap };

	explicit SceneNode(const std::string& name = DEFAULT_STRING.data());
	virtual ~SceneNode() = default;

	// Scene nodes can't be copied.
	SceneNode(const SceneNode&) = delete;
	SceneNode& operator=(const SceneNode&) = delete;

	void attachChild(Ptr child);
	Ptr detachChild(const SceneNode& node);

	// Returns the ID of the node.
	unsigned int getID() const;

	// Returns the transform relative to the game world.
	sf::Transform getWorldTransform() const;
	// Returns the position relative to the game world.
	sf::Vector2f getWorldPosition() const;

	// Returns this scene node's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const;

	// Returns the bounding box from before the node moved in this game tick, in world coordinates.
	// Nodes don't move by default, so it returns the current bounding box.
	virtual sf::FloatRect getLastCollisionBounds() const;

	// Returns the collision type of the group of this node and the other node's group entered as the argument.
	// * Collision with DefaultNodes and Animations are NoCollision.
	// * Collision between Player-Enemy is Overlap.
	// * Collision between Enemy-Enemy is NoCollision.
	// * Collision between Player-Upgrade is Overlap.
	// * Collision between Enemy-Upgrade is NoCollision.
	// * Collision between Player-DetectionZone is Overlap, DetectionZone with anything else is NoCollision.
	// * Collision between KillZone and Player or Enemy is Overlap, KillZone with anything else is NoCollision.
	// * Collision between PlayerProjectile-Player and EnemyProjectile-Enemy is NoCollision.
	// * Collision between two projectiles, and between a projectile and an Upgrade, is NoCollision.
	// * Collision of a projectile with anything else is Overlap.
	// * Boss follows the rules of Enemy, except that its collision with Platform and KillZone is NoCollision.
	// Everything else is Block.
	CollisionType getCollisionTypeWith(CollisionGroup otherGroup) const;

	// Returns the collision type of the group of this node and the other node's group, the other node entered as the argument.
	// Same rules as getCollisionTypeWith(CollisionGroup).
	CollisionType getCollisionTypeWith(const SceneNode& otherNode) const;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g.: If A hits B with its left side, A.onCollision(...) receives left.
	virtual void onCollision(SceneNode& other, CollisionSide side, float push = 0.f);

	void beginPlay();

	void update(sf::Time dt);							

private:
	virtual void beginPlayCurrent();
	void beginPlayChildren();

	// Should be overridden for individual updates in derived classes; invoke it through update().
	virtual void updateCurrent(sf::Time dt);
	void updateChildren(sf::Time dt);

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override final;
	// For derived classes to override if they will be drawn.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const;


/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:
	// Name of the scene node.
	std::string name;

	// Weight of the node, used for pushing entities. Must be positive.
	// Platforms and walls can't be pushed, regardless of their weight.
	float weight = DEFAULT_NODE_WEIGHT;

	// Every node belongs to a collision group, every group has a collision type.
	CollisionGroup collisionGroup = CollisionGroup::DefaultNode;

private:
	const unsigned int mID;
	std::vector<Ptr> mChildren;							// Container that keeps pointers to the node's children.
	SceneNode* mParent = nullptr;						// Pointer to the node's parent.

	bool mBegunPlay = false;
};