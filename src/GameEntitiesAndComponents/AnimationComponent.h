#pragma once

#include <cassert>
#include <type_traits>
#include <unordered_map>

#include <SFML/Graphics.hpp>

/*
*===============================================================
*					ANIMATION COMPONENT CLASS
*===============================================================
*/

// One animation on a sprite sheet. Its frames sit side by side on one row, starting at column 0.
struct AnimationClip
{
	AnimationClip(int row, int frameCount, sf::Time frameDuration, bool loop = true);

	int row = 0;								// Row index on the sprite sheet (0-based)
	int frameCount = 1;							// Total number of frames in the clip
	sf::Time frameDuration = sf::Time::Zero;	// Duration per frame
	bool isLooping = true;						// Should the animation loop when finished?

	// Returns how long it takes for this animation clip to end, assuming it doesn't loop.
	// It returns frame duration times frame count.
	sf::Time getClipDuration() const;
};

// Picks which frame of a sprite sheet to show. Clip IDs can be any enum class;
// give one component IDs from a single enum only, since different enums can share numbers.
class AnimationComponent
{
public:
	explicit AnimationComponent(sf::Vector2i frameSize);

	// Adds a new animation clip mapped to an entity-specific enum ID. 
	template <typename AnimID>
	void addClip(AnimID id, const AnimationClip& clip, bool playNow = false);

	// Plays the specified clip (does not restart if already playing unless resetIfSame is true).
	template <typename AnimID>
	void play(AnimID id, bool resetIfSame = false);

	template <typename AnimID>
	AnimID getCurrentClipID() const;

	void pause();
	void resume();
	bool isPaused() const;

	// Advances elapsed time, updates the current frame, and returns the active sf::IntRect.
	sf::IntRect update(sf::Time dt);

	// Returns the current frame index.
	int getCurrentFrameIndex() const;

	// Returns the current frame rectangle without advancing time.
	sf::IntRect getCurrentFrameRect() const;

	// Returns how long it takes for the current animation clip to end, assuming it doesn't loop.
	// It returns frame duration times frame count.
	sf::Time getCurrentClipDuration() const;

	bool isFinished() const;

	bool isLooping() const;

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	sf::Vector2i mFrameSize{ 0, 0 };
	std::unordered_map<int, AnimationClip> mClips;

	int mCurrentClip = -1;
	int mCurrentFrame = 0;

	sf::Time mElapsedTime = sf::Time::Zero;
	bool mFinished = false;
	bool mIsPaused = false;
};

template <typename AnimID>
void AnimationComponent::addClip(AnimID id, const AnimationClip& clip, bool playNow)
{
	static_assert(std::is_enum_v<AnimID>, "AnimationComponent::addClip requires an enum type.");
	int key = static_cast<int>(id);
	mClips.insert_or_assign(key, clip);

	if (playNow)
	{
		play(id, true);
	}
}

template <typename AnimID>
void AnimationComponent::play(AnimID id, bool resetIfSame)
{
	static_assert(std::is_enum_v<AnimID>, "AnimationComponent::play requires an enum type.");
	int key = static_cast<int>(id);

	if (mClips.find(key) == mClips.end())
		return;

	if (mCurrentClip == key && !resetIfSame)
	{
		mIsPaused = false;
		return;
	}

	mCurrentClip = key;
	mCurrentFrame = 0;
	mElapsedTime = sf::Time::Zero;
	mFinished = false;
	mIsPaused = false;
}

template <typename AnimID>
AnimID AnimationComponent::getCurrentClipID() const
{
	static_assert(std::is_enum_v<AnimID>, "AnimationComponent::getCurrentClipID requires an enum type.");
	assert(mCurrentClip >= 0 && "No current clip found.");
	return static_cast<AnimID>(mCurrentClip);
}