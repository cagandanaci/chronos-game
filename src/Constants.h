#pragma once

#include <string_view>
#include <vector>

#include <SFML/Graphics.hpp>

#include "AnimationComponent.h"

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
inline constexpr sf::Time TIME_PER_FRAME		= sf::seconds(1/60.f);	
// The minimum distance of the joystick from its center needed for input detection, from 0 to 100. Per axis.
inline constexpr float JOYSTICK_DEADZONE		= 20.f;
// The distance the mouse needs to move from its last active position to become active again in the menus, in pixels.
inline constexpr float MOUSE_DEADZONE			= 5.f;
// The USB vendor ID of PlayStation controllers.
inline constexpr unsigned SONY_VENDOR_ID		= 0x054C;

// The volume of the music, from 0 to 100.
inline constexpr float MUSIC_VOLUME = 50.f;
// The sounds in the world have their full volume up to the first distance from the player, and can't be heard from the second one on.
inline constexpr float SOUND_MAX_VOLUME_DISTANCE = 400.f;
inline constexpr float SOUND_ZERO_VOLUME_DISTANCE = 1600.f;

/* ---------------------
		 Window
  ---------------------- */

// The width of the window
inline constexpr unsigned WINDOW_WIDTH			= 960;
// The height of the window
inline constexpr unsigned WINDOW_HEIGHT			= 540;

/* ---------------------
		   GUI
  ---------------------- */

// The period of one fade in and out for blinking text.
inline constexpr float FADE_PERIOD = 2.f;
// The background of the states that are pushed on top of the game.
inline constexpr sf::Color OVERLAY_BACKGROUND_COLOR{ 0, 0, 0, 180 };
// The time between the player's death and the "you died" screen.
inline constexpr sf::Time YOU_DIED_SCREEN_DELAY = sf::seconds(1.f);
// The time between the boss's death and its health bar becoming invisible.
inline constexpr sf::Time BOSS_BAR_INVISIBLE_DELAY = sf::seconds(2.f);
// Offset for the bar at 1:1 scale; if the bar is scaled up, the offset is scaled up automatically.
inline constexpr sf::Vector2f DEFAULT_HEALTH_BAR_OFFSET = { 3.f, 3.f };		 
// Offset of a bar's text from the bar's top left corner, in screen pixels. The text's bottom left corner is placed there.
inline constexpr sf::Vector2f DEFAULT_BAR_TEXT_OFFSET = { 0.f, -4.f };
inline constexpr unsigned DEFAULT_BAR_TEXT_SIZE = 16;

// The size of the temporary upgrade names, and the distance between two lines.
inline constexpr unsigned TEMP_UPGRADE_LIST_TEXT_SIZE = 20;
inline constexpr float TEMP_UPGRADE_LIST_LINE_HEIGHT = 22.f;
// The height of the permanent upgrade icons, and the space between two icons.
inline constexpr float PERM_UPGRADE_LIST_ICON_HEIGHT = 32.f;
inline constexpr float PERM_UPGRADE_LIST_ICON_SPACING = 8.f;

// The color overlay for the sprite when a button is selected.
inline constexpr sf::Color BUTTON_SPRITE_SELECTION_COLOR = sf::Color(160, 160, 160);
// The color overlay for the text when a button is selected.
inline constexpr sf::Color BUTTON_TEXT_SELECTION_COLOR = sf::Color(120, 120, 120);

// The default panel of the pop-ups on their texture, and the size of each of the 9 pieces it's split into.
inline constexpr sf::IntRect DEFAULT_POPUP_PANEL_RECT{ { 0, 0 }, { 48, 48 } };
inline constexpr float POPUP_PIECE_SIZE = 16.f;
// How much the pixels of the panel are scaled up.
inline constexpr float POPUP_PANEL_SCALE = 3.f;
// The size of a pop-up at 1:1 scale.
inline constexpr sf::Vector2f POPUP_SIZE{ 480.f, 240.f };

/* ---------------------
		Scene Node
  ---------------------- */

// Default node weight.
inline constexpr float DEFAULT_NODE_WEIGHT = 50.f;

/* ---------------------
		 Entity
  ---------------------- */

// Default entity max movement speed.
inline constexpr float DEFAULT_ENTITY_MAX_MOVEMENT_SPEED = 1000.f;
// Default entity max falling speed.
inline constexpr float DEFAULT_ENTITY_MAX_TERMINAL_SPEED = 5000.f;
// Default entity jumping speed. Positive, regardless of the axis.
inline constexpr float DEFAULT_ENTITY_JUMPING_SPEED = 1250.f;
// Default friction for grounded entities.
inline constexpr float DEFAULT_ENTITY_GROUND_DECELERATION = 4800.f;
// Default friction for airborne entities.
inline constexpr float DEFAULT_ENTITY_AIR_DECELERATION = 1200.f;
// Default factor acceleration is multiplied by while an entity is in air.
inline constexpr float DEFAULT_ENTITY_AIR_ACCELERATION_FACTOR = 0.6f;

/* ---------------------
		  Pawn
  ---------------------- */

// Default pawn damage.
inline constexpr float DEFAULT_PAWN_DAMAGE = 20.f;
// Default cooldown between two contact damages of a pawn.
inline constexpr sf::Time DEFAULT_PAWN_CONTACT_DAMAGE_COOLDOWN = sf::seconds(1.f);
// Default damage a pawn deals by touching another pawn.
inline constexpr float DEFAULT_PAWN_CONTACT_DAMAGE = 10.f;
// Default knockback velocity of a contact hit, given for a right-facing pawn.
inline constexpr sf::Vector2f DEFAULT_PAWN_CONTACT_KNOCKBACK_VELOCITY{ 800.f, -500.f };
// Default time after a fire animation finishes before the pawn can fire again.
inline constexpr sf::Time DEFAULT_PAWN_FIRE_COOLDOWN = sf::seconds(1.f);

// The volume of the sounds a pawn makes when it attacks, from 0 to 100.
inline constexpr float PAWN_ATTACK_SOUND_VOLUME = 50.f;


/* ---------------------
		  World
  ---------------------- */

inline constexpr sf::Vector2f ROOM_1_PLAYER_SPAWN{ 100.f, 0.f };

/* ---------------------
		Projectile
 ---------------------- */

 // Default projectile damage.
inline constexpr float DEFAULT_PROJECTILE_DAMAGE = 10.f;
// Default projectile speed.
inline constexpr float DEFAULT_PROJECTILE_SPEED = 1600.f;
// Default projectile frame size.
inline constexpr sf::Vector2i DEFAULT_PROJECTILE_FRAME_SIZE{ 32, 32 };
// Default spawn offset, in frame pixels.
inline constexpr sf::Vector2f DEFAULT_PROJECTILE_OFFSET{ 20.f, 0.f };
// Default projectile scale.
inline constexpr sf::Vector2f DEFAULT_PROJECTILE_SCALE{ 1.f, 1.f };
// Default frame duration of the projectile clips.
inline constexpr sf::Time DEFAULT_PROJECTILE_CLIP_FRAME_DURATION = sf::seconds(0.2f);
// Default fly clip of a projectile. Must loop.
inline const AnimationClip DEFAULT_PROJECTILE_FLY_CLIP{ 0, 1, DEFAULT_PROJECTILE_CLIP_FRAME_DURATION, true };
// Default collision clip of a projectile. Must not loop.
inline const AnimationClip DEFAULT_PROJECTILE_COLLISION_CLIP{ 0, 1, DEFAULT_PROJECTILE_CLIP_FRAME_DURATION, false };

/* ---------------------
		  Player
 ---------------------- */

// The frame size for player sprite sheet.
inline constexpr sf::Vector2i PLAYER_FRAME_SIZE{ 96, 64 };
// Size of the player hitbox.
inline constexpr sf::FloatRect PLAYER_HITBOX{ { 46.f, 22.f }, { 5.f, 42.f } };
// Player maximum health.
inline constexpr float PLAYER_MAX_HEALTH = 100.f;
// Player knockback.
inline constexpr sf::Vector2f PLAYER_KNOCKBACK_VELOCITY{ 500.f, -400.f };
// Player hitstun duration.
inline constexpr sf::Time PLAYER_HITSTUN_DURATION = sf::seconds(0.5f);
// Player horizontal acceleration while moving.
inline constexpr float PLAYER_ACCELERATION = 4000.f;
// Player scale in the world.
inline constexpr sf::Vector2f PLAYER_SCALE{ 4.f, 4.f };
// Player acceleration towards the facing direction during the first damage frame of an attack.
inline constexpr float PLAYER_ATTACK_SLIDE_ACCELERATION = 8000.f;
// Player attack 1 damage box.
inline constexpr sf::FloatRect PLAYER_ATTACK_1_DAMAGEBOX{ { 53.f, 33.f }, { 45.f, 20.f } };
// Player attack 1 damage frames.
inline const std::vector<int> PLAYER_ATTACK_1_DAMAGE_FRAMES{ 3, 4, 5 };
// Player attack 2 damage box.
inline constexpr sf::FloatRect PLAYER_ATTACK_2_DAMAGEBOX{ { 35.f, 8.f }, { 50.f, 56.f } };
// Player attack 2 damage frames.
inline const std::vector<int> PLAYER_ATTACK_2_DAMAGE_FRAMES{ 3, 4 };
// Player attack 3 damage box.
inline constexpr sf::FloatRect PLAYER_ATTACK_3_DAMAGEBOX{ { 25.f, 7.f }, { 70.f, 57.f } };
// Player attack 3 damage frames.
inline const std::vector<int> PLAYER_ATTACK_3_DAMAGE_FRAMES{ 3, 4 };
// Player attack combo window duration.
inline constexpr sf::Time PLAYER_ATTACK_COMBO_WINDOW = sf::seconds(0.25f);
// Player slide duration.
inline constexpr sf::Time PLAYER_SLIDE_DURATION = sf::seconds(0.4f);
// Player attack damages.
inline constexpr float PLAYER_ATTACK_1_DAMAGE = 20.f;
inline constexpr float PLAYER_ATTACK_2_DAMAGE = 25.f;
inline constexpr float PLAYER_ATTACK_3_DAMAGE = 35.f;
// Player movement speed in god mode.
inline constexpr float PLAYER_GOD_MODE_SPEED = 900.f;
// Player damage multiplier in god mode.
inline constexpr float PLAYER_GOD_MODE_DAMAGE_MULTIPLIER = 10000.f;
// Player heal settings.
inline constexpr int PLAYER_MAX_HEALS = 3;
inline constexpr float PLAYER_HEAL_AMOUNT = 60.f;
inline constexpr sf::Color PLAYER_HEAL_COLOR{ 100, 255, 100 };
inline constexpr sf::Time PLAYER_HEAL_COLOR_DURATION = sf::seconds(0.2f);

/* ---------------------
		  Upgrade
 ---------------------- */

// The time a temporary upgrade lasts by default.
inline constexpr sf::Time DEFAULT_TEMP_UPGRADE_DURATION = sf::seconds(10.f);
// The time the heal upgrade lasts. Longer than the others, because the player doesn't heal often.
inline constexpr sf::Time TEMP_UPGRADE_HEAL_DURATION = sf::seconds(30.f);
// The chance of a temporary upgrade spawning when an enemy dies, as a percentage.
inline constexpr int TEMP_UPGRADE_SPAWN_CHANCE = 75;
// What the temporary upgrades multiply.
inline constexpr float TEMP_UPGRADE_DAMAGE_MULTIPLIER = 2.f;
inline constexpr float TEMP_UPGRADE_HEAL_MULTIPLIER = 1.2f;
inline constexpr float TEMP_UPGRADE_SPEED_MULTIPLIER = 1.5f;
inline constexpr float TEMP_UPGRADE_RESISTANCE_MULTIPLIER = 1.5f;
// What the permanent upgrades add.
inline constexpr float PERM_UPGRADE_MAX_HEALTH = 50.f;
inline constexpr float PERM_UPGRADE_RESISTANCE = 1.f;
inline constexpr float PERM_UPGRADE_DAMAGE = 10.f;

// Upgrade frame sizes and hitboxes.
inline constexpr sf::Vector2i TEMP_UPGRADE_FRAME_SIZE{ 8, 8 };
inline constexpr sf::FloatRect TEMP_UPGRADE_HITBOX{ { 0.f, 0.f }, { 8.f, 8.f } };
inline constexpr sf::Vector2i HEALERS_WILL_FRAME_SIZE{ 64, 64 };
inline constexpr sf::FloatRect HEALERS_WILL_HITBOX{ { 16.f, 0.f }, { 32.f, 64.f } };
inline constexpr sf::Vector2i SHIELD_OF_ATLAS_FRAME_SIZE{ 64, 64 };
inline constexpr sf::FloatRect SHIELD_OF_ATLAS_HITBOX{ { 22.f, 0.f }, { 21.f, 64.f } };
inline constexpr sf::Vector2i LASER_SWORD_FRAME_SIZE{ 104, 112 };
inline constexpr sf::FloatRect LASER_SWORD_HITBOX{ { 40.f, 0.f }, { 25.f, 101.f } };

// The first idle frames of the permanent upgrades on their sheets, without the empty space around them. Used by the GUI.
inline constexpr sf::IntRect HEALERS_WILL_ICON_RECT{ { 16, 80 }, { 32, 32 } };
inline constexpr sf::IntRect SHIELD_OF_ATLAS_ICON_RECT{ { 13, 77 }, { 38, 38 } };
inline constexpr sf::IntRect LASER_SWORD_ICON_RECT{ { 24, 155 }, { 56, 69 } };

/* ---------------------
		  Enemy
 ---------------------- */

// Default enemy max health
inline constexpr float DEFAULT_ENEMY_MAX_HEALTH = 100.f;
// Default enemy movement speed
inline constexpr float DEFAULT_ENEMY_MOVEMENT_SPEED = 200.f;
// The part of the overlap that enemies push each other by in every tick.
inline constexpr float ENEMY_SOFT_PUSH_FACTOR = 0.15f;
// Default enemy hitstun duration
inline constexpr sf::Time DEFAULT_ENEMY_HITSTUN_DURATION = sf::seconds(0.4f);
// Default enemy cooldown duration
inline constexpr sf::Time DEFAULT_ENEMY_ATTACK_COOLDOWN = sf::seconds(1.f);
// Default enemy patrol radius
inline constexpr float DEFAULT_ENEMY_PATROL_RADIUS = 200.f;
// An enemy standing this much higher or lower than its patrol center is on another floor.
inline constexpr float ENEMY_FLOOR_CHANGE_HEIGHT = 10.f;
// How far in front of its hitbox an enemy checks for a ledge, in its frame pixels.
inline constexpr float ENEMY_LEDGE_PROBE_DISTANCE = 12.f;
// Default detection zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_DETECTION_ZONE{ { 0, 0 }, { 300.f, 150.f } };
// Default pursuit zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_ENGAGE_ZONE{ { 0, 0 }, { 550.f, 200.f } };
// Default attack zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_ATTACK_ZONE{ { 0, 0 }, { 125, 150.f } };
// Default shield zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_SHIELD_ZONE{ { 0, 0 }, { 225.f, 150.f } };
// Default ranged zone.
inline constexpr sf::FloatRect DEFAULT_ENEMY_RANGED_ZONE{ { 0, 0 }, { 425, 150.f } };
// Default enemy knockback velocity, given for a right-facing enemy.
inline constexpr sf::Vector2f DEFAULT_ENEMY_KNOCKBACK_VELOCITY{ 800.f, -500.f };
// Default time it takes for an enemy to start raising its shield after the player enters its shield zone.
inline constexpr sf::Time DEFAULT_ENEMY_SHIELD_REACTION_TIME = sf::seconds(0.125f);
// Default time an enemy keeps its shield up after the player leaves its shield zone.
inline constexpr sf::Time DEFAULT_ENEMY_SHIELD_LOWER_TIME = sf::seconds(1.f);
// Default time an enemy stays red after it gets hit.
inline constexpr sf::Time DEFAULT_ENEMY_HIT_COLOR_DURATION = sf::seconds(0.1f);

inline constexpr sf::Time DEFAULT_ENEMY_BODY_DURATION = sf::seconds(5.f);

/* ---------------------
		Shield
 ---------------------- */

// A hit blocked by a shield causes this fraction of the pawn's hitstun duration.
inline constexpr float BLOCKED_HIT_HITSTUN_MULTIPLIER = 0.25f;
// A hit blocked by a shield causes this fraction of the knockback's horizontal velocity.
inline constexpr float BLOCKED_HIT_KNOCKBACK_MULTIPLIER = 0.15f;

/* ---------------------
		  Knight
 ---------------------- */

// Knight maximum health.
inline constexpr float KNIGHT_MAX_HEALTH = 100.f;
// Knight weight
inline constexpr float KNIGHT_WEIGHT = 80.f;
// Knight frame size
inline constexpr sf::Vector2i KNIGHT_FRAME_SIZE{ 128, 128 };
// Knight hitbox
inline constexpr sf::FloatRect KNIGHT_HITBOX{ { 15.f, 65.f },{ 26.f, 63.f } };
// Knight zone origin, at zone center.
inline constexpr sf::Vector2f KNIGHT_ZONE_ORIGIN{ 28.f, 68.f };
// Knight damage box, active on attack frame 4.
inline constexpr sf::FloatRect KNIGHT_DAMAGEBOX{ { 15.f, 48.f }, { 86.f, 80.f } };
// Knight attack damage frames.
inline const std::vector<int> KNIGHT_ATTACK_DAMAGE_FRAMES{ 4 };
// Knight shield reaction time.
inline constexpr sf::Time KNIGHT_SHIELD_REACTION_TIME = sf::seconds(0.75f);

/* ---------------------
		  Minotaur
 ---------------------- */

// Minotaur maximum health.
inline constexpr float MINOTAUR_MAX_HEALTH = 200.f;
inline constexpr float MINOTAUR_WEIGHT = 200.f;
// Minotaur damage.
inline constexpr float MINOTAUR_DAMAGE = 40.f;
// Minotaur knockback velocity, given for a right-facing minotaur.
inline constexpr sf::Vector2f MINOTAUR_KNOCKBACK_VELOCITY{ 1000.f, -600.f };
// Minotaur frame size
inline constexpr sf::Vector2i MINOTAUR_FRAME_SIZE{ 128, 128 };
// Minotaur hitbox
inline constexpr sf::FloatRect MINOTAUR_HITBOX{ { 41.f, 45.f },{ 34.f, 83.f } };
// Minotaur zone origin, at zone center.
inline constexpr sf::Vector2f MINOTAUR_ZONE_ORIGIN{ 58.f, 52.f };
// Minotaur attack damagebox.
inline constexpr sf::FloatRect MINOTAUR_ATTACK_DAMAGEBOX{ { 70.f, 48.f }, { 62.f, 70.f } };
// Minotaur attack damage frames.
inline const std::vector<int> MINOTAUR_ATTACK_DAMAGE_FRAMES{ 3 };


/* ---------------------
		  Robot
 ---------------------- */

// Robot maximum health.
inline constexpr float ROBOT_MAX_HEALTH = 200.f;
inline constexpr float ROBOT_WEIGHT = 200.f;
// Robot frame size
inline constexpr sf::Vector2i ROBOT_FRAME_SIZE{ 160, 96 };
// Robot hitbox
inline constexpr sf::FloatRect ROBOT_HITBOX{ { 41.f, 28.f },{ 76.f, 68.f } };
// Robot hitbox while its shield is up. Wider on the front so it covers the shield.
inline constexpr sf::FloatRect ROBOT_SHIELD_UP_HITBOX{ { 41.f, 28.f },{ 80.f, 68.f } };
// Robot patrol radius
inline constexpr float ROBOT_PATROL_RADIUS = 300.f;
// Robot zone origin, at zone center. Level with the middle of the player's hitbox when both are on the same floor.
inline constexpr sf::Vector2f ROBOT_ZONE_ORIGIN{ 79.f, 72.f };
// Robot zone heights, about 80 px in the world. The player isn't seen on floors at least 125 px higher or lower.
inline constexpr float ROBOT_ZONE_HEIGHT = 22.f;
inline constexpr float ROBOT_ENGAGE_ZONE_HEIGHT = 23.f;
// Robot scale in the world.
inline constexpr sf::Vector2f ROBOT_SCALE{ 3.5f, 3.5f };
// Robot shoot 1 projectile spawn frames.
inline const std::vector<int> ROBOT_SHOOT_1_FIRE_FRAMES{ 3 };
// Robot shoot 1 projectile spawn offset in frame pixels, given for a right-facing robot.
inline constexpr sf::Vector2f ROBOT_SHOOT_1_FIRE_OFFSET{ 0.f, -14.f };
// Robot shoot 2 projectile spawn frames.
inline const std::vector<int> ROBOT_SHOOT_2_FIRE_FRAMES{ 3, 5 };
// Robot shoot 2 projectile spawn offset in frame pixels, given for a right-facing robot.
inline constexpr sf::Vector2f ROBOT_SHOOT_2_FIRE_OFFSET{ -13.f, 5.f };
// Robot bullet hitbox.
inline constexpr sf::FloatRect ROBOT_BULLET_HITBOX{ { -1.f, -1.f }, { 6.f, 6.f } };
// Robot bullet frame size.
inline constexpr sf::Vector2i ROBOT_BULLET_FRAME_SIZE{ 4, 4 };
// Robot bullet scale.
inline constexpr sf::Vector2f ROBOT_BULLET_SCALE{ 4.f, 4.f };

/* ---------------------
		Boss Robot
----------------------- */

// The time a boss waits after it enters the view, before it starts acting.
inline constexpr sf::Time DEFAULT_BOSS_ENTRANCE_DELAY = sf::seconds(1.f);
// Boss robot max health.
inline constexpr float BOSS_ROBOT_MAX_HEALTH = 400.f;
// Boss robot scale.
inline constexpr sf::Vector2f BOSS_ROBOT_SCALE{ 4.f, 4.f };
// Boss robot hitbox. Covers the torso and legs, without the head and the forearms.
inline constexpr sf::FloatRect BOSS_ROBOT_HITBOX{ { 58.f, 40.f }, { 44.f, 56.f } };
// Boss robot zone origin, at zone center.
inline constexpr sf::Vector2f BOSS_ROBOT_ZONE_ORIGIN{ 79.f, 36.f };
// Boss robot death ray damage.
inline constexpr float BOSS_ROBOT_DAMAGE = 70.f;
// Boss robot bullet damage.
inline constexpr float BOSS_ROBOT_BULLET_DAMAGE = 8.f;
// Boss robot time after a shoot animation finishes before it can shoot again.
inline constexpr sf::Time BOSS_ROBOT_FIRE_COOLDOWN = sf::seconds(1.f);
// Boss robot time after a death ray finishes before it can fire another.
inline constexpr sf::Time BOSS_ROBOT_ATTACK_COOLDOWN = sf::seconds(8.f);
// Boss robot knockback velocity, given for a right-facing boss.
inline constexpr sf::Vector2f BOSS_ROBOT_KNOCKBACK_VELOCITY{ 1000.f, -400.f };
// Boss robot shoot animation's projectile spawn frames.
inline const std::vector<int> BOSS_ROBOT_SHOOT_FIRE_FRAMES{ 3, 5, 7, 9, 11 };

// The time the boss robot keeps its shield up before it jumps out of it.
inline constexpr sf::Time BOSS_ROBOT_JUMP_REACTION_TIME = sf::seconds(0.5f);
// Boss robot shield reaction time.
inline constexpr sf::Time BOSS_ROBOT_SHIELD_REACTION_TIME = BOSS_ROBOT_JUMP_REACTION_TIME * 4.f;
// Boss robot jumping speed.
inline constexpr float BOSS_ROBOT_JUMPING_SPEED = 1500.f;
// The distance of the boss robot's jump points from the room's left and right walls.
inline constexpr float BOSS_ROBOT_JUMP_POINT_WALL_DISTANCE = 100.f;
// The time between two decisions of the boss robot to charge or not.
inline constexpr sf::Time BOSS_ROBOT_CHARGE_DECISION_COOLDOWN = sf::seconds(2.f);
// The chance of the boss robot choosing to charge in a decision, in percent.
inline constexpr int BOSS_ROBOT_CHARGE_CHANCE = 25;
// The boss robot doesn't choose to charge if the player's feet are further above or below its own than this.
inline constexpr float BOSS_ROBOT_CHARGE_MAX_HEIGHT_DIFFERENCE = 50.f;
// Boss robot charge speed and contact damage.
inline constexpr float BOSS_ROBOT_CHARGE_SPEED = DEFAULT_ENEMY_MOVEMENT_SPEED * 7.5f;
inline constexpr float BOSS_ROBOT_CHARGE_CONTACT_DAMAGE = DEFAULT_PAWN_CONTACT_DAMAGE * 5.f;

// The frame of the boss robot's death ray animation where the death ray nodes start playing.
inline constexpr int BOSS_ROBOT_DEATH_RAY_PLAY_FRAME = 3;
// Top left position of the death ray start, in the boss robot's frame pixels (sheet notes).
inline constexpr sf::Vector2f BOSS_ROBOT_DEATH_RAY_POSITION{ 66.f, 27.f };
// Boss robot death ray damagebox. Its width is practically infinite.
inline constexpr sf::FloatRect BOSS_ROBOT_DEATH_RAY_DAMAGEBOX{ { 102.f, 44.f }, { 200000.f, 31.f } };
// Boss robot death ray damage frames.
inline const std::vector<int> BOSS_ROBOT_DEATH_RAY_DAMAGE_FRAMES{ 10, 11, 12 };

/* ---------------------
		Death Ray
----------------------- */

// Death ray start frame size.
inline constexpr sf::Vector2i DEATH_RAY_START_FRAME_SIZE{ 64, 64 };
// Death ray frame size. The ray is tiled by this width.
inline constexpr sf::Vector2i DEATH_RAY_FRAME_SIZE{ 32, 64 };
// Frame count of both death ray sheets.
inline constexpr int DEATH_RAY_FRAME_COUNT = 13;
// Frame duration of both death ray animations.
inline constexpr sf::Time DEATH_RAY_FRAME_DURATION = sf::seconds(0.1f);

/* ---------------------
		  Wizard
 ---------------------- */

// Wizard maximum health.
inline constexpr float WIZARD_MAX_HEALTH = 100.f;
// Wizard frame size
inline constexpr sf::Vector2i WIZARD_FRAME_SIZE{ 128, 128 };
// Wizard hitbox
inline constexpr sf::FloatRect WIZARD_HITBOX{ { 38.f, 66.f }, { 21.f, 62.f } };
// Wizard zone origin, at zone center. Level with the middle of the player's hitbox when both are on the same floor.
inline constexpr sf::Vector2f WIZARD_ZONE_ORIGIN{ 28.f, 100.f };

// Wizard zone sizes. Detection is 200 px wider than the default, the others are 100 px wider.
// Their heights are replaced by the zone heights below.
inline constexpr sf::Vector2f WIZARD_DETECTION_ZONE_SIZE{ 500.f, 150.f };
inline constexpr sf::Vector2f WIZARD_ENGAGE_ZONE_SIZE{ 650.f, 200.f };
inline constexpr sf::Vector2f WIZARD_ATTACK_ZONE_SIZE{ 175.f, 150.f };
inline constexpr sf::Vector2f WIZARD_SHIELD_ZONE_SIZE{ 225.f, 150.f };
inline constexpr sf::Vector2f WIZARD_RANGED_ZONE_SIZE{ 525.f, 150.f };
// Wizard zone heights, about 80 px in the world. The player isn't seen on floors at least 125 px higher or lower.
inline constexpr float WIZARD_ZONE_HEIGHT = 26.f;
inline constexpr float WIZARD_ENGAGE_ZONE_HEIGHT = 27.f;

// Wizard damagebox for attack 1 (slash).
inline constexpr sf::FloatRect WIZARD_ATTACK_1_DAMAGEBOX{ { 68.f, 75.f }, { 47.f, 37.f } };
// Wizard attack 1 damage frames.
inline const std::vector<int> WIZARD_ATTACK_1_DAMAGE_FRAMES{ 2 };
// Wizard damagebox for attack 2 (thrust).
inline constexpr sf::FloatRect WIZARD_ATTACK_2_DAMAGEBOX{ { 76.f, 86.f }, { 48.f, 17.f } };
// Wizard attack 2 damage frames.
inline const std::vector<int> WIZARD_ATTACK_2_DAMAGE_FRAMES{ 2, 3 };

// Wizard attack 3 (flame) damageboxes. The box changes during the clip:
// A: frame 3, B: frame 4, C: frames 5-8, D: frame 9, E: frames 10-11.
inline constexpr sf::FloatRect WIZARD_ATTACK_3_DAMAGEBOX_A{ { 54.f, 74.f }, { 40.f, 20.f } };
inline constexpr sf::FloatRect WIZARD_ATTACK_3_DAMAGEBOX_B{ { 54.f, 74.f }, { 58.f, 20.f } };
inline constexpr sf::FloatRect WIZARD_ATTACK_3_DAMAGEBOX_C{ { 68.f, 42.f }, { 66.f, 88.f } };
inline constexpr sf::FloatRect WIZARD_ATTACK_3_DAMAGEBOX_D{ { 66.f, 62.f }, { 70.f, 44.f } };
inline constexpr sf::FloatRect WIZARD_ATTACK_3_DAMAGEBOX_E{ { 66.f, 74.f }, { 66.f, 20.f } };
// Wizard attack 3 damage frames.
inline const std::vector<int> WIZARD_ATTACK_3_DAMAGE_FRAMES{ 3, 4, 5, 6, 7, 8, 9, 10, 11 };
// The wizard always uses attack 3 when the player's horizontal distance is in this range (world pixels).
inline constexpr float WIZARD_ATTACK_3_MIN_DISTANCE = 100.f;
inline constexpr float WIZARD_ATTACK_3_MAX_DISTANCE = 175.f;

// Wizard shoot projectile spawn frames.
inline const std::vector<int> WIZARD_SHOOT_FIRE_FRAMES{ 6 };
// Wizard shoot projectile spawn offset in frame pixels, given for a right-facing wizard.
inline constexpr sf::Vector2f WIZARD_SHOOT_FIRE_OFFSET{ 55.f, -17.f };
// Wizard's time after a shoot animation finishes before it can shoot again.
inline constexpr sf::Time WIZARD_FIRE_COOLDOWN = sf::seconds(1.f);

// Wizard fireball hitbox.
inline constexpr sf::FloatRect WIZARD_FIREBALL_HITBOX{ { 48.f, 29.f }, { 10.f, 9.f } };
// Wizard fireball frame size.
inline constexpr sf::Vector2i WIZARD_FIREBALL_FRAME_SIZE{ 64, 64 };
// Wizard fireball scale.
inline constexpr sf::Vector2f WIZARD_FIREBALL_SCALE{ 2.f, 2.f };
// Wizard fireball fly animation: the first frames of the sheet's first row.
inline constexpr int WIZARD_FIREBALL_FLY_FRAME_COUNT = 2;
inline constexpr int WIZARD_FIREBALL_COLLIDE_FRAME_COUNT = 12;
inline constexpr sf::Time WIZARD_FIREBALL_FLY_FRAME_DURATION = sf::seconds(0.1f);
inline constexpr sf::Time WIZARD_FIREBALL_COLLIDE_FRAME_DURATION = sf::seconds(0.025f);
// Wizard fireball speed and damage.
inline constexpr float WIZARD_FIREBALL_SPEED = 1250.f;
inline constexpr float WIZARD_FIREBALL_DAMAGE = 20.f;


/* ---------------------
		Teleporter
 ---------------------- */

// Teleporter hitbox in frame pixels. One pixel wide in the center, so the player has to walk into the middle of it.
inline constexpr sf::FloatRect TELEPORTER_HITBOX{ { 31.5f, 0.f }, { 1.f, 64.f } };

/* ---------------------
		  Room 1
 ---------------------- */

// Scale of the enemies in room 1 (knight and wizard).
inline constexpr sf::Vector2f ROOM1_SCALE{ 3.f, 3.f };
