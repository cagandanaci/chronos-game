#pragma once

#include "BaseState.h"

#include <cassert>
#include <functional>
#include <memory>
#include <unordered_map>
#include <vector>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*						STATE STACK CLASS
*===============================================================
*/

class StateStack
{
public:
	explicit StateStack(State::Context context);
	
	// Non-Copyable
	StateStack(const StateStack&) = delete;
	StateStack& operator=(const StateStack&) = delete;

	template <typename T>
	void registerState(StateID stateID);

	void processEvents(const sf::Event& event);
	void update(sf::Time dt);
	void draw();

	void requestAction(StackAction action, StateID id = StateID::Null);
	void requestPush(StateID id);
	void requestPop();
	void requestClear();

	bool isEmpty() const;

private:
	State::Ptr createState(StateID stateID);
	void applyPendingChanges();

	struct PendingAction
	{
		PendingAction(StackAction action, StateID stateID = StateID::Null) : action(action), stateID(stateID) {}

		StackAction action;
		StateID stateID;
	};

/*==================================================================
*							MEMBER DATA
*=================================================================*/

	State::Context mContext;
	std::vector<State::Ptr> mStack;
	std::vector<PendingAction> mPendingList;
	std::unordered_map<StateID, std::function<State::Ptr()>> mFactories;

	// True while applyPendingChanges runs. A request made then, e.g. from a state's constructor, is unsafe.
	bool mApplyingChanges = false;
};

template<typename T>
void StateStack::registerState(StateID stateID)
{
	assert(mFactories.end() == mFactories.find(stateID));

	mFactories[stateID] = [this]()
	{
		return std::make_unique<T>(*this, mContext);
	};
}