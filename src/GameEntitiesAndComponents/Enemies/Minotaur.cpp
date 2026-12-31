#include "Minotaur.h"

Minotaur::Minotaur(
	const sf::Texture& texture,
	const Player* player,
	const std::string& name)
	: Enemy(texture, player, MINOTAUR_FRAME_SIZE, MINOTAUR_HITBOX, MINOTAUR_ZONE_ORIGIN, MINOTAUR_MAX_HEALTH, {}, name)
{
	mDamage = MINOTAUR_DAMAGE;
	knockbackVelocity = MINOTAUR_KNOCKBACK_VELOCITY;
	weight = MINOTAUR_WEIGHT;

	addAnimationClip(AnimID::Idle, AnimationClip(0, 10, sf::seconds(0.1f)), true);
	addAnimationClip(AnimID::Walk, AnimationClip(1, 12, sf::seconds(0.1f)));
	addAnimationClip(AnimID::Attack, AnimationClip(2, 7, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(3, 3, hitstun / 3.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(4, 5, sf::seconds(0.1f), false));

	attackSounds = { SoundID::HeavySwordAttack };
	hitSounds = { SoundID::SwordHit1, SoundID::SwordHit2, SoundID::SwordHit3 };
}

void Minotaur::onAttackStart()
{
	Enemy::onAttackStart();

	mDamagebox = MINOTAUR_ATTACK_DAMAGEBOX;
	mDamageFrames = MINOTAUR_ATTACK_DAMAGE_FRAMES;
}

void Minotaur::updateAnimations()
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
		playAnimation(AnimID::Attack);

		break;
	case ActionState::Hurt:
		playAnimation(AnimID::Hurt, mRestartHurtAnimation);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	}
}
