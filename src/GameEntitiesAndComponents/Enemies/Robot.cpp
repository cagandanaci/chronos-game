#include "Robot.h"
#include "Random.h"

Robot::Robot(const sf::Texture& texture,
	const Player* player,
	ProjectileData projectileData,
	const std::string& name)
	: Enemy(texture, player, ROBOT_FRAME_SIZE, ROBOT_HITBOX, ROBOT_ZONE_ORIGIN, ROBOT_MAX_HEALTH, projectileData, name)
{
	addAnimationClip(AnimID::Idle, AnimationClip(0, 2, sf::seconds(0.15f)));
	addAnimationClip(AnimID::Move, AnimationClip(1, 4, sf::seconds(0.1f)), true);
	addAnimationClip(AnimID::Shoot1, AnimationClip(2, 8, sf::seconds(0.12f), false));
	addAnimationClip(AnimID::Shoot2, AnimationClip(4, 7, sf::seconds(0.12f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(5, 5, hitstun / 5.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(6, 10, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::ShieldRaise, AnimationClip(3, 7, sf::seconds(0.05f), false));
	addAnimationClip(AnimID::ShieldUp, AnimationClip(8, 3, sf::seconds(0.15f)));
	weight = ROBOT_WEIGHT;

	fireVariation = 2;
	patrolRadius = ROBOT_PATROL_RADIUS;

	meleeEnabled = false;
	rangedEnabled = true;
	shieldEnabled = true;
	hasShieldRaiseAnimation = true;

	setZoneHeights(ROBOT_ZONE_HEIGHT, ROBOT_ENGAGE_ZONE_HEIGHT);
}

void Robot::updateCurrent(sf::Time dt)
{
	Enemy::updateCurrent(dt);

	// The hitbox covers the shield while it's up, so touching the shield counts as touching the robot.
	setHitbox(mActionState == ActionState::Shielded ? ROBOT_SHIELD_UP_HITBOX : ROBOT_HITBOX);
}

void Robot::onFireStart()
{
	Enemy::onFireStart();

	switch (getFireVariant())
	{
	case 1:
		projectileComp.data.damage = 20.f;
		mFireFrames = ROBOT_SHOOT_1_FIRE_FRAMES;
		mFireOffset = ROBOT_SHOOT_1_FIRE_OFFSET;

		break;
	case 2:
		projectileComp.data.damage = 10.f;
		mFireFrames = ROBOT_SHOOT_2_FIRE_FRAMES;
		mFireOffset = ROBOT_SHOOT_2_FIRE_OFFSET;
	
		break;
	}
}

void Robot::updateAnimations()
{
	switch (mActionState)
	{
	case ActionState::Idle:
		playAnimation(AnimID::Idle);

		break;
	case ActionState::Moving:
		playAnimation(AnimID::Move);

		break;
	case ActionState::Hurt:
		playAnimation(AnimID::Hurt, mRestartHurtAnimation);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	case ActionState::RaisingShield:
		playAnimation(AnimID::ShieldRaise);

		break;
	case ActionState::Shielded:
		playAnimation(AnimID::ShieldUp);

		break;
	case ActionState::Firing:
		switch (getFireVariant())
		{
		case 1:
			playAnimation(AnimID::Shoot1);

			break;
		case 2:
			playAnimation(AnimID::Shoot2);

			break;
		}

		break;
	}
}
