#include "ProjectileComponent.h"
#include "Pawn.h"
#include "SceneNode.h"

ProjectileComponent::ProjectileComponent(
	const Pawn& owner,
	const sf::Texture& projectileTexture,
	sf::Vector2i frameSize,
	const AnimationClip& flyClip,
	float projectileDamage,
	sf::Time fireCooldown,
	float projectileSpeed)
	: mOwner(owner)
	, mTexture(projectileTexture)
	, mFrameSize(frameSize)
	, mFlyClip(flyClip)
	, mSpeed(projectileSpeed)
	, mDamage(projectileDamage)
	, mCooldown(fireCooldown)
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

	auto projectile = std::make_unique<Projectile>(
		mTexture,
		mFrameSize,
		// Change here
		sf::FloatRect(),
		mFlyClip,
		&mOwner,
		mSpeed,
		mDamage
	);

	float dir = mOwner.getFacingDirection();
	sf::Vector2f spawnPos = mOwner.getPosition() + sf::Vector2f(spawnOffset.x * dir, spawnOffset.y);
	projectile->setPosition(spawnPos);

	Projectile* rawPtr = projectile.get();
	targetLayer.attachChild(std::move(projectile));

	mCooldownTimer = mCooldown;
	return rawPtr;
}

void ProjectileComponent::setProjectileSpeed(float speed)
{
	mSpeed = speed;
}

float ProjectileComponent::getProjectileSpeed() const
{
	return mSpeed;
}

void ProjectileComponent::setProjectileDamage(float damage)
{
	mDamage = damage;
}

float ProjectileComponent::getProjectileDamage() const
{
	return mDamage;
}

void ProjectileComponent::setFireCooldown(sf::Time cooldown)
{
	mCooldown = cooldown;
}

sf::Time ProjectileComponent::getFireCooldown() const
{
	return mCooldown;
}