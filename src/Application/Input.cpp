#include "Input.h"
#include "Constants.h"

#include <cmath>

namespace 
{
	static std::array<bool, static_cast<size_t>(Input::ID::Null)> pressedButtons;

	// False while the window doesn't have focus. No input counts as pressed then.
	bool inputActive = false;

	// True while the joystick is used, false while the keyboard and mouse are used.
	bool joystickActive = false;

	// Buttons that were held during a state change. They don't count as pressed until they are released.
	std::array<bool, static_cast<size_t>(Input::ID::Null)> ignoredButtons{};

	// Returns true if the button is physically held, even if the input is ignored or the window doesn't have focus.
	bool getInputDefinition(Input::ID id)
	{
		using Input::ID;

		// The keyboard and mouse are used if the joystick gets disconnected.
		const bool useJoystick = joystickActive && sf::Joystick::isConnected(0);
		const auto AxisX = sf::Joystick::Axis::X;
		const auto AxisY = sf::Joystick::Axis::Y;
		const auto AxisPovX = sf::Joystick::Axis::PovX;
		const auto AxisPovY = sf::Joystick::Axis::PovY;

		// Xbox and PlayStation controllers have different button indices. Every controller that isn't made by Sony uses the Xbox indices.
		const bool isDualshock = useJoystick && sf::Joystick::getIdentification(0).vendorId == SONY_VENDOR_ID;

		switch (id)
		{
		case ID::MoveLeft:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisX) <= -JOYSTICK_DEADZONE
				|| sf::Joystick::getAxisPosition(0, AxisPovX) <= -JOYSTICK_DEADZONE;

			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A);
		case ID::MoveRight:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisX) >= JOYSTICK_DEADZONE
				|| sf::Joystick::getAxisPosition(0, AxisPovX) >= JOYSTICK_DEADZONE;

			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D);
		case ID::MoveUp:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisY) <= -JOYSTICK_DEADZONE
				|| sf::Joystick::getAxisPosition(0, AxisPovY) >= JOYSTICK_DEADZONE;

			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W);
		case ID::MoveDown:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisY) >= JOYSTICK_DEADZONE
				|| sf::Joystick::getAxisPosition(0, AxisPovY) <= -JOYSTICK_DEADZONE;

			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S);
		case ID::Jump:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 1 : 0);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space);
		case ID::Attack:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 0 : 2);
			else
				return sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
		case ID::Slide:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 2 : 1);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::LControl)
				|| sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::RControl);
		case ID::Heal:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, 3);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::C);
		case ID::SelectNext:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisPovY) <= -JOYSTICK_DEADZONE;
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Tab);
		case ID::SelectPrevious:
			if (useJoystick)
				return sf::Joystick::getAxisPosition(0, AxisPovY) >= JOYSTICK_DEADZONE;
			else
				return false;
		case ID::Accept:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 1 : 0);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Enter);
		case ID::Cancel:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 2 : 1);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape);
		case ID::Pause:
			if (useJoystick)
				return sf::Joystick::isButtonPressed(0, isDualshock ? 9 : 7);
			else
				return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape);
		case ID::ToggleGodMode:
			// Always on the keyboard, it's only used for debugging.
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::RShift) && sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::G);
		case ID::Null:
			break;
		}

		return false;
	}
}
	
void Input::update(const sf::Window& window)
{
	inputActive = window.hasFocus();
	
	for (size_t i = 0; i < pressedButtons.size(); i++)
	{
		const ID id = static_cast<ID>(i);

		// A button is ignored only until it's released.
		if (!getInputDefinition(id))
			ignoredButtons[i] = false;

		pressedButtons[i] = isPressed(id);
	}
}

void Input::ignoreHeldButtons()
{
	for (size_t i = 0; i < ignoredButtons.size(); i++)
	{
		if (getInputDefinition(static_cast<ID>(i)))
			ignoredButtons[i] = true;
	}
}

void Input::processEvents(const sf::Event& event)
{
	// Joystick events are sent even if the window doesn't have focus.
	if (!inputActive)
		return;

	if (event.is<sf::Event::KeyPressed>() || event.is<sf::Event::MouseButtonPressed>())
	{
		joystickActive = false;
	}
	else if (const auto* buttonPressed = event.getIf<sf::Event::JoystickButtonPressed>())
	{
		if (buttonPressed->joystickId == 0)
			joystickActive = true;
	}
	else if (const auto* moved = event.getIf<sf::Event::JoystickMoved>())
	{
		// The other axes aren't used, and the triggers of some controllers don't rest at zero.
		const bool isUsedAxis = moved->axis == sf::Joystick::Axis::X || moved->axis == sf::Joystick::Axis::Y
			|| moved->axis == sf::Joystick::Axis::PovX || moved->axis == sf::Joystick::Axis::PovY;

		if (moved->joystickId == 0 && isUsedAxis && std::abs(moved->position) >= JOYSTICK_DEADZONE)
			joystickActive = true;
	}
}

bool Input::isAnyInputPressed(sf::Event event)
{
	// Joystick events are sent even if the window doesn't have focus.
	if (!inputActive)
		return false;

	// The mouse uses released, so the click doesn't also press a button in the menu it opens.
	return event.is<sf::Event::JoystickButtonPressed>() ||
		event.is<sf::Event::MouseButtonReleased>() ||
		event.is<sf::Event::KeyPressed>();
}

bool Input::isPressed(ID id)
{
	return inputActive && !ignoredButtons[static_cast<size_t>(id)] && getInputDefinition(id);
}

bool Input::isJustPressed(ID id)
{
	bool result = isPressed(id) && !pressedButtons[static_cast<size_t>(id)];

	return result;
}
