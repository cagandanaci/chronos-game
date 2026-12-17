#include "Robot.h"
#include "Random.h"

Robot::Robot(const sf::Texture& texture,
	const Player* player,
	ProjectileData projectileData,
	const std::string& name)
	: Enemy(texture, player, ROBOT_FRAME_SIZE, ROBOT_HITBOX, ROBOT_ZONE_ORIGIN, ROBOT_MAX_HEALTH, projectileData, name)
{
	addAnimationClip(AnimID::Idle, AnimationClip(0, 2, sf::seconds(0.15f)));
	addAnimationClip(AnimID::Walk, AnimationClip(1, 4, sf::seconds(0.1f)), true);
	addAnimationClip(AnimID::Shoot1, AnimationClip(2, 8, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Shoot2, AnimationClip(4, 7, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(5, 5, hitstunDuration / 5.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(6, 10, sf::seconds(0.1f), false));

	fireVariation = 2;

	meleeEnabled = false;
	rangedEnabled = true;
}

void Robot::onFireStart()
{
	Enemy::onFireStart();

	switch (getFireVariant())
	{
	case 0:
		mFireFrame = 3;
		mFireOffset = { 0.f, -55.f };

		break;
	case 1:
		mFireFrame = 3;
		mFireOffset = { -50.f, 18.f };;
	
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
		playAnimation(AnimID::Walk);

		break;
	case ActionState::Hurt:
		playAnimation(AnimID::Hurt);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	case ActionState::Firing:
		switch (getFireVariant())
		{
		case 0:
			playAnimation(AnimID::Shoot1);

			break;
		case 1:
			playAnimation(AnimID::Shoot2);

			break;
		}

		break;
	}
}
