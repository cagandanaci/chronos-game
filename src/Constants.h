#pragma once

#include <string_view>

#include <SFML/Graphics.hpp>

inline constexpr std::string_view DEFAULT_STRING = "default";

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

inline constexpr sf::Vector2f ROOM_1_PLAYER_SPAWN{ 300.f, -200.f };

/* ---------------------
		Projectile
 ---------------------- */

 // Default projectile damage.
inline constexpr float DEFAULT_PROJECTILE_DAMAGE = 10.f;
// Default projectile speed.
inline constexpr float DEFAULT_PROJECTILE_SPEED = 1600.f;
// Default projectile frame size.
inline constexpr sf::Vector2i DEFAULT_PROJECTILE_FRAME_SIZE{ 32, 32 };
// Default spawn offset
inline constexpr sf::Vector2f DEFAULT_PROJECTILE_OFFSET{ 20.f, 0.f };

/* ---------------------
		  Player
 ---------------------- */

// The frame size for player sprite sheet.
inline constexpr sf::Vector2i PLAYER_FRAME_SIZE{ 96, 64 };
// Size of the player hitbox.
inline constexpr sf::FloatRect PLAYER_HITBOX{ { 46.f, 27.f }, { 6.f, 37.f } };
// Player maximum health.
inline constexpr float PLAYER_MAX_HEALTH = 100.f;
// Player knockback.
inline constexpr sf::Vector2f PLAYER_KNOCKBACK_VELOCITY{ 600.f, -500.f };

/* ---------------------
		  Enemy
 ---------------------- */

// Default enemy max health
inline constexpr float DEFAULT_ENEMY_MAX_HEALTH = 100.f;
// Default enemy movement speed
inline constexpr float DEFAULT_ENEMY_MOVEMENT_SPEED = 300.f;
// Default enemy hitstun duration
inline constexpr sf::Time DEFAULT_ENEMY_HITSTUN_DURATION = sf::seconds(0.4f);
// Default enemy cooldown duration
inline constexpr sf::Time DEFAULT_ENEMY_ATTACK_COOLDOWN = sf::seconds(1.f);
// Default enemy patrol radius
inline constexpr float DEFAULT_ENEMY_PATROL_RADIUS = 200.f;
// Default detection zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_DETECTION_ZONE{ { 0, 0 }, { 300.f, 150.f } };
// Default pursuit zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_ENGAGE_ZONE{ { 0, 0 }, { 550.f, 200.f } };
// Default attack zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_ATTACK_ZONE{ { 0, 0 }, { 125, 150.f } };
// Default ranged zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_RANGED_ZONE{ { 0, 0 }, { 425, 150.f } };
// Default enemy knockback velocity, given for a right-facing enemy.
inline constexpr sf::Vector2f DEFAULT_ENEMY_KNOCKBACK_VELOCITY{ 800.f, -500.f };

/* ---------------------
		  Knight
 ---------------------- */

// Knight maximum health.
inline constexpr float KNIGHT_MAX_HEALTH = 100.f;
// Knight frame size
inline constexpr sf::Vector2i KNIGHT_FRAME_SIZE{ 128, 128 };
// Knight hitbox
inline constexpr sf::FloatRect KNIGHT_HITBOX{ { 15.f, 65.f },{ 26.f, 63.f } };
// Knight zone origin, at zone center.
inline constexpr sf::Vector2f KNIGHT_ZONE_ORIGIN{ 28.f, 68.f };
// Knight damage box, active on attack frame 4.
inline constexpr sf::FloatRect KNIGHT_DAMAGEBOX{ { 26.f, 48.f }, { 86.f, 80.f } };


/* ---------------------
		  Robot
 ---------------------- */

// Robot maximum health.
inline constexpr float ROBOT_MAX_HEALTH = 200.f;
// Robot frame size
inline constexpr sf::Vector2i ROBOT_FRAME_SIZE{ 160, 96 };
// Robot hitbox
inline constexpr sf::FloatRect ROBOT_HITBOX{ { 41.f, 28.f },{ 76.f, 68.f } };
// Robot zone origin, at zone center.
inline constexpr sf::Vector2f ROBOT_ZONE_ORIGIN{ 79.f, 36.f };
