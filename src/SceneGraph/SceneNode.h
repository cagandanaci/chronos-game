#pragma once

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
	enum class CollisionGroup { Player, Enemy, WorldStatic, Projectile, Platform, Upgrade, DefaultNode };
	enum class CollisionType { NoCollision, Block, Overlap };

	SceneNode() = default;
	virtual ~SceneNode() = default;

	// Scene nodes can't be copied.
	SceneNode(const SceneNode&) = delete;
	SceneNode& operator=(const SceneNode&) = delete;

	void attachChild(Ptr child);
	Ptr detachChild(const SceneNode& node);

	// Returns the transform relative to the game world.
	sf::Transform getWorldTransform() const;

	// Returns this scene node's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const;

	// Returns the collsion type of the group of this node and the other node's group entered as the argument.
	virtual CollisionType getCollisionTypeWith(CollisionGroup otherGroup) const;

	// Returns the collsion type of the group of this node and the other node's group, the other node entered as the argument.
	virtual CollisionType getCollisionTypeWith(const SceneNode& otherNode) const;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g.: If A hits B with its left side, A.onCollision(...) receives left.
	virtual void onCollision(const SceneNode& other, CollisionSide side);

	// Returns true if the node is a pawn.
	virtual bool isPawn() const;

	void update(sf::Time dt);							

private:

	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override final;
	// For derived classes to override if they will be drawn.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const;

	// Should be overridden for individual updates in derived classes; invoke it through update().
	virtual void updateCurrent(sf::Time dt);
	void updateChildren(sf::Time dt);

protected:

/*==================================================================
*							MEMBER DATA
*=================================================================*/


	// Every node belongs to a collision group, every group has a collision type.
	// NoCollision ignores collisions.
	// Overlap detects collisions but doesn't push the collided node.
	// Block detects collisions and pushes the collided node.
	CollisionGroup collisionGroup = CollisionGroup::DefaultNode;

private:

	std::vector<Ptr> mChildren;							// Container that keeps pointers to the node's children.
	SceneNode* mParent = nullptr;						// Pointer to the node's parent.
};