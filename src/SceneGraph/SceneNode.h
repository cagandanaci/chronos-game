#pragma once

/*
*===============================================================
*					SCENE NODE CLASS 
*===============================================================
*/

// TODO(Türkalp): Inherit the "Entity" class from the scene node.
// Implement physics for it, giving it its own velocity and acceleration members.
// Its updateCurrent function should update entities.
// Every entity must move by mVelocity * dt during each update.
// Gravity will constantly accelerate it toward the ground (positive-y direction) while the entity is not grounded.
// Also add a bool mGravity.

// Resources will be given to particular scene nodes in Room.cpp's buildScene function.

// TODO(Bedirdhan): Inherit the "SpriteNode" class.
// Sprite nodes are scene nodes with sprites.
// An implementation can be found in the game development book we have been using.

class SceneNode : public sf::Transformable, public sf::Drawable
{
public:
	using Ptr = std::unique_ptr<SceneNode>;

	SceneNode() = default;
	// Scene nodes can't be copied.
	SceneNode(const SceneNode&) = delete;
	SceneNode& operator=(const SceneNode&) = delete;
	virtual ~SceneNode() = default;

	void attachChild(Ptr child);
	Ptr detachChild(const SceneNode& node);

	// Returns the transform relative to the game world.
	sf::Transform getWorldTransform() const;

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

	std::vector<Ptr> mChildren;							// Container that keeps pointers to class' children.
	SceneNode* mParent = nullptr;						// Pointer to class' parent
};