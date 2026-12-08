#pragma once

// Math
inline constexpr float PI = 3.14159265f; 

// Game
inline constexpr sf::Time TIME_PER_FRAME		= sf::seconds(1/60.f);	// 60 FPS

// Window
inline constexpr unsigned WINDOW_WIDTH			= 800;
inline constexpr unsigned WINDOW_HEIGHT			= 600;

// GUI
inline constexpr float FADE_PERIOD = 2.f;
	// Offset for the bar at 1:1 scale, if the bar is scaled up the offset will be scaled up automatically.
inline constexpr sf::Vector2f DEFAULT_HEALTH_BAR_OFFSET = { 3.f, 3.f };		 

inline constexpr sf::Color BUTTON_SPRITE_SELECTION_COLOR = sf::Color(160, 160, 160);
inline constexpr sf::Color BUTTON_TEXT_SELECTION_COLOR = sf::Color(120, 120, 120);

// World
inline constexpr sf::Vector2f BOUNDS_SIZE = { WINDOW_WIDTH * 3, WINDOW_HEIGHT };
inline constexpr sf::Vector2f SPAWN_POSITION = { 200.f, 400.f };

