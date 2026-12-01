#include "World.h"

World::World(sf::RenderWindow& window, const TextureManager& textureManager)
	: mWindow(window),
	mWorldView(window.getDefaultView()),
	mTextureManager(textureManager),
	mBackground(mTextureManager.get(TextureID::Background)),

	// Temporary sprite initializations (frame size: 96x64)
	mTempSprite(mTextureManager.get(TextureID::Player), { 96, 64 }),
	mTempSprite2(mTextureManager.get(TextureID::Player), { 96, 64 })
{
	// First TempSprite (uses PlayerAnim enum)
	mTempSprite.mAnimComp.addClip(PlayerAnim::Idle, { 0, 8, sf::seconds(0.1f),  true });
	mTempSprite.mAnimComp.addClip(PlayerAnim::Running, { 1, 8, sf::seconds(0.08f), true });
	mTempSprite.mAnimComp.addClip(PlayerAnim::Attack1, { 8, 7, sf::seconds(0.08f), true });
	mTempSprite.mAnimComp.play(PlayerAnim::Running);

	mTempSprite.mSprite.setTextureRect(mTempSprite.mAnimComp.getCurrentFrameRect());
	mTempSprite.mSprite.setScale({ 3.f, 3.f });
	mTempSprite.mSprite.setPosition({ 250.f, 300.f });

	// Second TempSprite (uses SecondTestAnim enum)
	mTempSprite2.mAnimComp.addClip(SecondTestAnim::Slide, { 6,  4, sf::seconds(0.1f),  true });
	mTempSprite2.mAnimComp.addClip(SecondTestAnim::Attack3, { 10, 9, sf::seconds(0.08f), true });
	mTempSprite2.mAnimComp.addClip(SecondTestAnim::Died, { 12, 13, sf::seconds(0.1f), true });
	mTempSprite2.mAnimComp.play(SecondTestAnim::Attack3);

	mTempSprite2.mSprite.setTextureRect(mTempSprite2.mAnimComp.getCurrentFrameRect());
	mTempSprite2.mSprite.setScale({ 3.f, 3.f });
	mTempSprite2.mSprite.setPosition({ 550.f, 300.f });
}

void World::processEvents(const std::optional<sf::Event> event)
{
	mTempSprite.processEvents(event);
	mTempSprite2.processEvents(event);
}

void World::update(sf::Time dt)
{
	mTempSprite.update(dt);
	mTempSprite2.update(dt);
}

void World::render()
{
	mWindow.draw(mBackground);
	mWindow.draw(mTempSprite.mSprite);
	mWindow.draw(mTempSprite2.mSprite);
}