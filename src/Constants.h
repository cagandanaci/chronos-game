#pragma once

/* ---------------------
		 Math
  ---------------------- */
	
// The number pi.
inline constexpr float PI = 3.14159265f; 

/* ---------------------
		 Physics
  ---------------------- */

// In px/s^2 as units.	
// Affects velocity on the +y axis while the entity isn't grounded.
inline constexpr float GRAVITY = 3000; 

// Minimum acceleration values. If acceleration becomes lower than the value in x, acceleration.x becomes zero. Same with y.
inline constexpr sf::Vector2f MIN_ACCELERATION = { 300.f, 300.f };
// Minimum velocity values. If velocity becomes lower than the value in y, velocity.y becomes zero. velocity.x is handled by friction.
inline constexpr sf::Vector2f MIN_VELOCITY = { 50.f, 50.f };

/* ---------------------
		 Game
  ---------------------- */

// Expected time per frame, used for the fixed time step in the game loop.
inline constexpr sf::Time TIME_PER_FRAME		= sf::seconds(1/60.f);	// 60 FPS

/* ---------------------
		 Window
  ---------------------- */

// The width of the window
inline constexpr unsigned WINDOW_WIDTH			= 800;
// The height of the window
inline constexpr unsigned WINDOW_HEIGHT			= 600;

/* ---------------------
		   GUI
  ---------------------- */

// The period of one fade in and out for blinking text.
inline constexpr float FADE_PERIOD = 2.f;
// Offset for the bar at 1:1 scale; if the bar is scaled up, the offset is scaled up automatically.
inline constexpr sf::Vector2f DEFAULT_HEALTH_BAR_OFFSET = { 3.f, 3.f };		 

// The color overlay for the sprite when a button is selected.
inline constexpr sf::Color BUTTON_SPRITE_SELECTION_COLOR = sf::Color(160, 160, 160);
// The color overlay for the text when a button is selected.
inline constexpr sf::Color BUTTON_TEXT_SELECTION_COLOR = sf::Color(120, 120, 120);

/* ---------------------
		  World
  ---------------------- */

/* ---------------------
		  Player
 ---------------------- */

// The frame size for player sprite sheet.
inline constexpr sf::Vector2i PLAYER_FRAME_SIZE{ 96, 64 };
inline constexpr sf::FloatRect PLAYER_HITBOX{ { 46.f, 27.f }, { 6.f, 37.f } };

/* ---------------------
		Projectile
 ---------------------- */

inline constexpr float DEFAULT_PROJECTILE_SPEED = 700.f;
inline constexpr sf::Vector2i DEFAULT_PROJECTILE_FRAME_SIZE{ 32, 32 };

