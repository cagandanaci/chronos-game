#include "StateStack.h"
#include "Input.h"
#include "Debug.h"

StateStack::StateStack(State::Context context)
	: mContext(context)
{}

void StateStack::processEvents(const sf::Event& event)
{
	for (auto it = mStack.rbegin(); it != mStack.rend(); ++it)
	{
		if (!(*it)->processEvents(event))
			break;
	}

	applyPendingChanges();
}

void StateStack::update(sf::Time dt)
{
	for (auto it = mStack.rbegin(); it != mStack.rend(); ++it)
	{
		if (!(*it)->update(dt))
			break;
	}

	applyPendingChanges();
}

void StateStack::draw()
{
	for (auto it = mStack.begin(); it != mStack.end(); ++it)
	{
		(*it)->draw();
	}
}

// Functions

void StateStack::requestAction(StackAction action, StateID id)
{
#ifdef _DEBUG

	// Adding to the pending list while applyPendingChanges loops over it can reallocate it mid-loop.
	if (mApplyingChanges)
		DEBUG_LOG_ONCE("A stack action was requested while the pending changes were being applied, e.g. from a state's constructor. This is undefined behavior.");

#endif // _DEBUG

	mPendingList.emplace_back(action, id);
}

void StateStack::requestPush(StateID id)
{
	requestAction(StackAction::Push, id);
}

void StateStack::requestPop()
{
	requestAction(StackAction::Pop);
}

void StateStack::requestClear()
{
	requestAction(StackAction::Clear);
}

bool StateStack::isEmpty() const
{
	return mStack.empty();
}

State::Ptr StateStack::createState(StateID stateID)
{
	auto found = mFactories.find(stateID);
	assert(found != mFactories.end());

	return found->second();
}

void StateStack::applyPendingChanges()
{
	if (mPendingList.empty())
		return;

	mApplyingChanges = true;

	for (const PendingAction change : mPendingList)
	{
		switch (change.action)
		{
		case StackAction::Push:
			mStack.push_back(createState(change.stateID));
			break;
		case StackAction::Pop:
			assert(!isEmpty() && "StateStack cannot pop while the stack is empty.");
			mStack.pop_back();
			break;
		case StackAction::Clear:
			mStack.clear();
			break;
		}
	}

	mPendingList.clear();
	mApplyingChanges = false;

	Input::ignoreHeldButtons();
}
