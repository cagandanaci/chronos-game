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

	SceneNode() = default;
	virtual ~SceneNode() = default;

	// Scene nodes can't be copied.
	SceneNode(const SceneNode&) = delete;
	SceneNode& operator=(const SceneNode&) = delete;

	void attachChild(Ptr child);
	Ptr detachChild(const SceneNode& node);

	// Returns the transform relative to the game world.
	sf::Transform getWorldTransform() const;

	// Returns this sprite's bounding box in world coordinates.	
	virtual sf::FloatRect getCollisionBounds() const;

	// Function called when scene node collides with another collidable node. 
	// "side" is the side of this node that was hit.
	// e.g: If A hits B with its left side, A.onCollision(...) recieves left.
	virtual void onCollision(const sf::FloatRect otherBounds, CollisionSide side);

	void update(sf::Time dt);							
private:
	virtual void draw(sf::RenderTarget& target, sf::RenderStates states) const override final;
	// For derived classes to override if they will be drawn.
	virtual void drawCurrent(sf::RenderTarget& target, sf::RenderStates states) const;

	// Should be overridden for individual updates in derived classes; invoke it through update().
	virtual void updateCurrent(sf::Time dt);
	void updateChildren(sf::Time dt);

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	std::vector<Ptr> mChildren;							// Container that keeps pointers to the node's children.
	SceneNode* mParent = nullptr;						// Pointer to the node's parent.
};