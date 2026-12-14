#pragma once

#include "Entity.h"
#include "ProjectileComponent.h"

/*
*===============================================================
*					PAWN ABSTRACT CLASS
*===============================================================
*/

class Pawn : public Entity
{
public:

	// Every class derived from Pawn directly should have a value added here.
	enum class Type
	{
		Player,
		Enemy,
	};

	// Action holds a function that gets called inside the execute action.
	// This function describes the behaviour of the pawn when that action is executed.
	using Action = std::function<void()>;

	enum class ActionID
	{
		MoveLeft,
		MoveRight,
		Jump,
		Slide,
		Attack
	};

	enum class ActionState;

	enum class StateExitCondition;

	Pawn(
		const sf::Texture& texture, 
		sf::Vector2i frameSize, 
		sf::FloatRect hitbox, 
		sf::Time hitstunDuration = sf::Time::Zero, 
		float maxHealth = 100.f,  
		const std::string& name = "default"
	);

	virtual ~Pawn() = default;

	// Returns the ID of the executed action in this game tick. Returns std::nullopt if no action was executed.
	std::optional<ActionID> getExecutedAction() const;

	// Returns the pawn's health.
	float getHealth() const;

	// Returns true if the entity is alive.
	bool isAlive() const;

	// Returns the damagebox of the pawn.
	sf::FloatRect getDamagebox() const;

	// Returns the pawn's resistance to damage.
	float getResistance() const;

	// Sets the pawn's resistance to damage.
	void setResistance(float resistance);

	// Handles how actions will be applied. Is called inside the Pawn::updateCurrent.
	virtual void handleActions() = 0;

	// Makes pawn take damage. Knocks back the pawn by replacing its speed with knockbackVelocity if it isn't a zero vector.
	virtual void takeDamage(float damage, sf::Vector2f knockbackVelocity = sf::Vector2f());

	// Executes the action of the corresponding action ID.
	void executeAction(ActionID id);

	// Returns the state's exit condition.
	StateExitCondition getExitCondition(ActionState state);

	// Updates the entity. Call Pawn::updateCurrent in derived classes.
	virtual void updateCurrent(sf::Time dt) override;

protected:

	// Adds the action to the map and makes the ID its key.
	void addAction(ActionID id, Action action);

	/*===========================================
	*				PAWN STATES
	===========================================*/

public:

	enum class ActionState
	{
		Idle,
		Moving,
		Rolling,
		Jumping,
		Falling,
		Attacking,
		Hurt,
		Dead
	};

	enum class StateExitCondition
	{
		Null,				// For Idle
		WhenActionStops,	// For Moving
		WhenCounterStops,	// For Hurt
		WhenAnimationStops, // For Rolling, Attacking
		Conditional			// For Jumping, Falling, and use with another condition, like mGrounded.
	};

	ActionState actionState = ActionState::Idle;

/*==================================================================
*							MEMBER DATA
*=================================================================*/

public:

	// Disables entity from taking damage.
	bool invincible = false;
	// The time takes to keep entity stunned on hit. Set it to zero if no stun is demanded.
	sf::Time hitstunDuration = sf::Time::Zero;
	// The pawn's damage.
	float damage = 20.f;

protected:
	// Stores the ID's of every pawn hit in an attack animation.
	// Used in order to assure every pawn is only hit once by an animation, 
	// and not hit multiple times if the animation has multiple frames where 
	// the damage box is active.
	// It is cleared automatically by pawn when an animation is finished.
	std::vector<unsigned int> mHitListPerSwing;

private:
	// Stores the executed action in the last game tick.
	std::optional<ActionID> mExecutedAction = std::nullopt;
	// The pawn's maximum health.
	float mMaxHealth;
	// The pawn's health.
	float mHealth;
	// The pawn's resistance to damage. Damage is divided by it in takeDamage.
	float mResistance = 1;
	// The timer that counts down hitstun.
	sf::Time mActionTimer = sf::Time::Zero;
	// The damage box causes the pawn it collides with to take damage.
	// It should only be active in fitting frames, not the whole animation.
	sf::FloatRect mDamagebox;
	// The list of the frames it is active.
	// Should be updated in updateAnimations.
	std::vector<int> mDamageFrames;

	// Map that stores every action while assigning a key to it.
	std::unordered_map<ActionID, Action> mActions;

	// For debug
	bool mExecuteActionMessagePrinted = false;
};

// AnimID's that can be used are: Idle, Running, Attack1, Attack2, Attack3
class TestEntity : public Pawn
{
public:
	TestEntity(const sf::Texture& texture, sf::Vector2i frameSize, sf::FloatRect hitbox);

	virtual void updateCurrent(sf::Time dt) override;

	virtual void handleActions() override;

private:
	virtual void updateAnimations() override;
};

enum class TestAnimID
{
	Idle,
	Running,
	Attack1,
	Attack2,
	Attack3
};

