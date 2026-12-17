#include "Knight.h"

Knight::Knight(
	const sf::Texture& texture,
	const Player* player,
	const std::string& name)
	: Enemy(texture, player, KNIGHT_FRAME_SIZE, KNIGHT_HITBOX, KNIGHT_ZONE_ORIGIN, KNIGHT_MAX_HEALTH, {}, name)
{
	addAnimationClip(AnimID::Walk, AnimationClip(0, 8, sf::seconds(0.15f)), true);
	addAnimationClip(AnimID::Attack, AnimationClip(1, 5, sf::seconds(0.15f), false));
	addAnimationClip(AnimID::Idle, AnimationClip(4, 4, sf::seconds(0.1f)));

	mDamagebox = KNIGHT_DAMAGEBOX;
}

void Knight::updateAnimations()
{
	if (mActionState == ActionState::Idle)
		playAnimation(AnimID::Idle);

	if (mActionState == ActionState::Moving)
		playAnimation(AnimID::Walk);

	if (mActionState == ActionState::Attacking)
		playAnimation(AnimID::Attack);

	if (getAnimationClip<AnimID>() == AnimID::Attack && isAnimationFinished())
		resetAttackCooldown();
}
