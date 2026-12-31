#include "Knight.h"

Knight::Knight(
	const sf::Texture& texture,
	const Player* player,
	const std::string& name)
	: Enemy(texture, player, KNIGHT_FRAME_SIZE, KNIGHT_HITBOX, KNIGHT_ZONE_ORIGIN, KNIGHT_MAX_HEALTH, {}, name)
{
	mDamagebox = KNIGHT_DAMAGEBOX;
	shieldReactionTime = KNIGHT_SHIELD_REACTION_TIME;
	shieldEnabled = true;
	weight = KNIGHT_WEIGHT;

	addAnimationClip(AnimID::Walk, AnimationClip(0, 8, sf::seconds(0.1f)), true);
	addAnimationClip(AnimID::Attack, AnimationClip(1, 6, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Hurt, AnimationClip(2, 2, hitstun / 2.f, false));
	addAnimationClip(AnimID::Dead, AnimationClip(3, 6, sf::seconds(0.1f), false));
	addAnimationClip(AnimID::Idle, AnimationClip(4, 4, sf::seconds(0.15f)));
	addAnimationClip(AnimID::ShieldUp, AnimationClip(5, 5, sf::seconds(0.1f)));

	attackSounds = { SoundID::SwordAttack2 };
	hitSounds = { SoundID::SwordHit2 };
	blockedSounds = { SoundID::MetalBlock1, SoundID::MetalBlock2, SoundID::MetalBlock3 };
}

void Knight::onAttackStart()
{
	Enemy::onAttackStart();

	switch (getAttackVariant())
	{
	case 1:
		mDamageFrames = KNIGHT_ATTACK_DAMAGE_FRAMES;
		break;
	}
}

void Knight::updateAnimations()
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
		playAnimation(AnimID::Hurt, mRestartHurtAnimation);

		break;
	case ActionState::Dead:
		playAnimation(AnimID::Dead);

		break;
	case ActionState::Attacking:
		playAnimation(AnimID::Attack);

		break;
	case ActionState::Shielded:
		playAnimation(AnimID::ShieldUp);

		break;
	}
}
