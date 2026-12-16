#include "ProjectileComponent.h"
#include "Pawn.h"
#include "SceneNode.h"

ProjectileComponent::ProjectileComponent(
	const Pawn& owner,
	const sf::Texture& projectileTexture,
	sf::Vector2i frameSize,
	sf::FloatRect hitbox,
	const AnimationClip& flyClip,
	float projectileSpeed,
	float projectileDamage,
	sf::Time fireCooldown)
	: speed(projectileSpeed)
	, damage(projectileDamage)
	, cooldown(fireCooldown)
	, mOwner(owner)
	, mTexture(projectileTexture)
	, mFrameSize(frameSize)
	, mHitbox(hitbox)
	, mFlyClip(flyClip)
{
}

void ProjectileComponent::update(sf::Time dt)
{
	if (mCooldownTimer > sf::Time::Zero)
	{
		mCooldownTimer -= (dt < mCooldownTimer) ? dt : mCooldownTimer;
	}
}

bool ProjectileComponent::canFire() const
{
	return mCooldownTimer <= sf::Time::Zero;
}

Projectile* ProjectileComponent::fire(SceneNode& targetLayer, sf::Vector2f spawnOffset)
{
	if (!canFire())
		return nullptr;

	float dir = mOwner.getFacingDirection();

	Projectile::OwnerType ownerType = (mOwner.getType() == Pawn::Type::Player)
		? Projectile::OwnerType::Player
		: Projectile::OwnerType::Enemy;

	auto projectile = std::make_unique<Projectile>(
		mTexture,
		mFrameSize,
		mHitbox,
		mFlyClip,
		ownerType,
		dir,
		speed,
		damage
	);

	// Use owner's world position because projectiles live in their own scene layer
	sf::Vector2f ownerWorldPos = mOwner.getWorldTransform().transformPoint(sf::Vector2f(0.f, 0.f));
	sf::Vector2f spawnPos = ownerWorldPos + sf::Vector2f(spawnOffset.x * dir, spawnOffset.y);
	projectile->setPosition(spawnPos);

	Projectile* rawPtr = projectile.get();
	targetLayer.attachChild(std::move(projectile));

	mCooldownTimer = cooldown;
	return rawPtr;
}
