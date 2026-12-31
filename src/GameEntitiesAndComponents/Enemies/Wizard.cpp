#include "Wizard.h"

Wizard::Wizard(const sf::Texture& texture,
	const Player* player,
	ProjectileData projectileData,
	const std::string& name)
	: Enemy(texture, player, WIZARD_FRAME_SIZE, WIZARD_HITBOX, WIZARD_ZONE_ORIGIN, WIZARD_MAX_HEALTH, projectileData, name)
{
	addAnimationClip(AnimID::Idle, AnimationClip(0, 7, sf::seconds(0.15f)), true);
	addAnimationClip(AnimID::Walk, AnimationClip(1, 6, sf::seconds(0.15f)));
	addAnimationClip(AnimID::Attack1, AnimationClip(2, 4, sf::seconds(0.15f), false));
	addAnimationClip(AnimID::Attack2, AnimationClip(3, 4, sf::seconds(0.15f), false));
	addAnimationClip(AnimID::Shoot, AnimationClip(4, 8, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Attack3, AnimationClip(5, 14, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(6, 3, hitstun / 3.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(7, 6, sf::seconds(0.15f), false));

	attackCooldown = sf::seconds(0.7f);
	fireCooldown = WIZARD_FIRE_COOLDOWN;
	attackVariation = 3;
	meleeEnabled = true;
	rangedEnabled = true;

	// Set from the largest zone to the smallest, so the zone rule holds after each call.
	setEngageZoneSize(WIZARD_ENGAGE_ZONE_SIZE);
	setRangedZoneSize(WIZARD_RANGED_ZONE_SIZE);
	setDetectionZoneSize(WIZARD_DETECTION_ZONE_SIZE);
	setShieldZoneSize(WIZARD_SHIELD_ZONE_SIZE);
	setAttackZoneSize(WIZARD_ATTACK_ZONE_SIZE);
	setZoneHeights(WIZARD_ZONE_HEIGHT, WIZARD_ENGAGE_ZONE_HEIGHT);
}

void Wizard::onFireStart()
{
	Enemy::onFireStart();

	mFireFrames = WIZARD_SHOOT_FIRE_FRAMES;
	mFireOffset = WIZARD_SHOOT_FIRE_OFFSET;
}

int Wizard::chooseAttackVariant() const
{
	const float distance = getPlayerDistanceX();
	if (distance >= WIZARD_ATTACK_3_MIN_DISTANCE && distance <= WIZARD_ATTACK_3_MAX_DISTANCE)
		return 3;

	return Enemy::chooseAttackVariant();
}

void Wizard::onAttackStart()
{
	Enemy::onAttackStart();

	switch (getAttackVariant())
	{
	case 1:
		mDamage = 10.f;
		mDamagebox = WIZARD_ATTACK_1_DAMAGEBOX;
		mDamageFrames = WIZARD_ATTACK_1_DAMAGE_FRAMES;
		attackSounds = { SoundID::SwordAttack1 };
		hitSounds = { SoundID::SwordHit1, SoundID::SwordHit2, SoundID::SwordHit3 };
		
		break;
	case 2:
		mDamage = 10.f;
		mDamagebox = WIZARD_ATTACK_2_DAMAGEBOX;
		mDamageFrames = WIZARD_ATTACK_2_DAMAGE_FRAMES;
		attackSounds = { SoundID::SwordAttack2 };
		hitSounds = { SoundID::SwordHit1, SoundID::SwordHit2, SoundID::SwordHit3 };

		break;
	case 3:
		mDamage = 25.f;
		mDamagebox = WIZARD_ATTACK_3_DAMAGEBOX_A;
		mDamageFrames = WIZARD_ATTACK_3_DAMAGE_FRAMES;
		attackSounds = { SoundID::FireballShoot };
		hitSounds = { SoundID::FireballHit };

		break;
	}
}

void Wizard::updateCurrent(sf::Time dt)
{
	Enemy::updateCurrent(dt);

	if (getAttackVariant() == 3)
	{
		switch (getCurrentFrameIndex())
		{
		case 4:
			mDamagebox = WIZARD_ATTACK_3_DAMAGEBOX_B;
			
			break;
		case 5:
			mDamagebox = WIZARD_ATTACK_3_DAMAGEBOX_C;
			
			break;
		case 9:
			mDamagebox = WIZARD_ATTACK_3_DAMAGEBOX_D;
			
			break;
		case 10:
			mDamagebox = WIZARD_ATTACK_3_DAMAGEBOX_E;
			
			break;
		default:
			break;
		}
	}
}

void Wizard::updateAnimations()
{
	switch (mActionState)
	{
	case ActionState::Idle:
		playAnimation(AnimID::Idle);

		break;
	case ActionState::Moving:
		playAnimation(AnimID::Walk);

		break;
	case ActionState::Attacking:
		switch (getAttackVariant())
		{
		case 1:
			playAnimation(AnimID::Attack1);

			break;
		case 2:
			playAnimation(AnimID::Attack2);

			break;
		case 3:
			playAnimation(AnimID::Attack3);

			break;
		}

		break;
	case ActionState::Firing:
		playAnimation(AnimID::Shoot);

		break;
	case ActionState::Hurt:
		playAnimation(AnimID::Hurt, mRestartHurtAnimation);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	}
}
