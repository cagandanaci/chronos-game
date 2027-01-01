#include "ProjectileComponent.h"
#include "Pawn.h"
#include "SceneNode.h"
#include "SoundPlayer.h"

#include <cmath>
#include <memory>
#include <utility>

ProjectileComponent::ProjectileComponent(
	const Pawn& owner,
	ProjectileData data)
	: data(data)
	, mOwner(owner)
{
}

bool ProjectileComponent::canFire() const
{
	return data.texture != nullptr;
}

void ProjectileComponent::fire(sf::Vector2f spawnOffset)
{
	if (!canFire())
		return;

	float dir = mOwner.getFacingDirection();

	auto projectile = std::make_unique<Projectile>(
		*data.texture,
		data.frameSize,
		data.hitbox,
		mOwner.getType(),
		dir,
		data.speed,
		data.damage,
		data.flyClip,
		data.collideClip
	);

	// The offset is in the owner's frame pixels, so it is scaled with the owner.
	const sf::Vector2f ownerScale = mOwner.getScale();
	const sf::Vector2f scaledOffset(spawnOffset.x * std::abs(ownerScale.x) * dir, spawnOffset.y * std::abs(ownerScale.y));

	// Use the center of the owner's hitbox in world coordinates because projectiles live in their own scene layer
	sf::Vector2f spawnPos = mOwner.getCollisionBounds().getCenter() + scaledOffset;
	projectile->setPosition(spawnPos);
	projectile->setScale(data.scale);
	projectile->setVolleyID(mOwner.getVolleyID());
	projectile->hitSounds = data.hitSounds;

	SoundPlayer::playRandom(data.attackSounds, mOwner.getID(), mOwner.getWorldPosition(), PAWN_ATTACK_SOUND_VOLUME);

	mCurrentProjectile = std::move(projectile);
}

Projectile::Ptr ProjectileComponent::takeCurrentProjectile()
{
	return std::move(mCurrentProjectile);
}
