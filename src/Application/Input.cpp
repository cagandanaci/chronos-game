#include "Input.h"
#include "Constants.h"

namespace 
{
	static std::array<bool, static_cast<size_t>(Input::ID::Null)> pressedButtons;

	// False while the window doesn't have focus. No input counts as pressed then.
	bool inputActive = false;
}
	
void Input::update(const sf::Window& window)
{
	inputActive = window.hasFocus();

	for (size_t i = 0; i < pressedButtons.size(); i++)
	{
		bool& button = pressedButtons[i];
		button = isPressed(static_cast<ID>(i));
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
	if (!inputActive)
		return false;

	const bool joystickConnected = sf::Joystick::isConnected(0);
	const auto AxisX = sf::Joystick::Axis::X;
	const auto AxisY = sf::Joystick::Axis::Y;
	const auto AxisPovX = sf::Joystick::Axis::PovX;
	const auto AxisPovY = sf::Joystick::Axis::PovY;

	// Xbox and PlayStation controllers have different button indices. Every controller that isn't made by Sony uses the Xbox indices.
	const bool isDualshock = joystickConnected && sf::Joystick::getIdentification(0).vendorId == SONY_VENDOR_ID;

	switch (id)
	{
	case ID::MoveLeft:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisX) <= -JOYSTICK_DEADZONE
			|| sf::Joystick::getAxisPosition(0, AxisPovX) <= -JOYSTICK_DEADZONE;

		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::A);
	case ID::MoveRight:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisX) >= JOYSTICK_DEADZONE
			|| sf::Joystick::getAxisPosition(0, AxisPovX) >= JOYSTICK_DEADZONE;

		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::D);
	case ID::MoveUp:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisY) <= -JOYSTICK_DEADZONE
			|| sf::Joystick::getAxisPosition(0, AxisPovY) >= JOYSTICK_DEADZONE;

		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::W);
	case ID::MoveDown:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisY) >= JOYSTICK_DEADZONE
			|| sf::Joystick::getAxisPosition(0, AxisPovY) <= -JOYSTICK_DEADZONE;

		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::S);
	case ID::Jump:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 1 : 0);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Space);
	case ID::Attack:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 0 : 2);
		else
			return sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
	case ID::Slide:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 2 : 1);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::LControl)
			|| sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::RControl);
	case ID::Heal:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, 3);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::C);
	case ID::SelectNext:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisPovY) <= -JOYSTICK_DEADZONE;
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Tab);
	case ID::SelectPrevious:
		if (joystickConnected)
			return sf::Joystick::getAxisPosition(0, AxisPovY) >= JOYSTICK_DEADZONE;
		else
			return false;
	case ID::Accept:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 1 : 0);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Enter);
	case ID::Cancel:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 2 : 1);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape);
	case ID::Pause:
		if (joystickConnected)
			return sf::Joystick::isButtonPressed(0, isDualshock ? 9 : 7);
		else
			return sf::Keyboard::isKeyPressed(sf::Keyboard::Scan::Escape);
	case ID::Null:
		break;
	}

	return false;
}

bool Input::isJustPressed(ID id)
{
	bool result = isPressed(id) && !pressedButtons[static_cast<size_t>(id)];

	return result;
}
