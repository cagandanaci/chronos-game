#pragma once

#include <SFML/Window.hpp>

namespace Input
{
	// Null must be the last one at all times.
	enum class ID { MoveLeft, MoveRight, MoveUp, MoveDown, Jump, Attack, Slide, Heal, SelectNext, SelectPrevious, Accept, Cancel, Pause, Null };

	// Updates the last pressed buttons list, and disables the input while the window doesn't have focus.
	// Call it once per tick, after everything that uses isJustPressed.
	void update(const sf::Window& window);

	// Switches to the joystick or to the keyboard and mouse, depending on which one the event came from.
	// Call it for every event, before the event is used anywhere else.
	void processEvents(const sf::Event& event);

	// Returns true if any input is pressed.
	bool isAnyInputPressed(sf::Event event);

	// Returns true if the real time input was pressed.
	bool isPressed(ID id);

	// Returns true if the real time input was pressed in this game tick and not in the last tick.
	bool isJustPressed(ID id);
}