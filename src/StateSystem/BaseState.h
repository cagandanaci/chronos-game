#pragma once

#include "ResourceManager.h"
#include "GameSave.h"
#include "GUI_Bar.h"
#include "GUI_BoundLabel.h"
#include "GUI_Button.h"
#include "GUI_Container.h"
#include "GUI_Image.h"
#include "GUI_Label.h"

#include <memory>

#include <SFML/Graphics.hpp>

class StateStack;

enum class StackAction
{
	Push,
	Pop,
	Clear
};

enum class StateID
{
	Title,
	MainMenu,
	Game,
	Pause,
	YouDied,
	Null
};

class State
{
public:
	using Ptr = std::unique_ptr<State>;

	struct Context
	{
		Context(sf::RenderWindow& window, TextureManager& textureManager, FontManager& fontManager, GameSave& gameSave);

		sf::RenderWindow* window;
		TextureManager* textureManager;
		FontManager* fontManager;
		GameSave* gameSave;
	};

	State(StateStack& stack, Context context);
	virtual ~State() = default;

	virtual bool processEvents(const sf::Event& event) = 0;
	virtual bool update(sf::Time dt) = 0;
	virtual void draw() = 0;

	void requestStackAction(StackAction action, StateID id = StateID::Null);
	void requestStackPush(StateID id);
	void requestStackPop();
	void requestStackClear();
	Context getContext() const;

private:
	StateStack& mStack;
	Context mContext;
};
