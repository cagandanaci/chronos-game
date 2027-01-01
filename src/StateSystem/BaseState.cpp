#include "BaseState.h"
#include "StateStack.h"

State::Context::Context(sf::RenderWindow& window, TextureManager& textureManager, FontManager& fontManager, GameSave& gameSave)
	: window(&window), textureManager(&textureManager), fontManager(&fontManager), gameSave(&gameSave)
{}

State::State(StateStack& stack, Context context)
	: mStack(stack), mContext(context)
{}

void State::requestStackAction(StackAction action, StateID id)
{
	mStack.requestAction(action, id);
}

void State::requestStackPush(StateID id)
{
	mStack.requestPush(id);
}

void State::requestStackPop()
{
	mStack.requestPop();
}

void State::requestStackClear()
{
	mStack.requestClear();
}

State::Context State::getContext() const
{
	return mContext;
}
