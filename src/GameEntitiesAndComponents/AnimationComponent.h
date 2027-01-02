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
	// Constructs the animation component with the size of a single frame on the sprite sheet.
	explicit AnimationComponent(sf::Vector2i frameSize);

	// Adds a new animation clip mapped to an entity-specific enum ID.
	// If playNow is true, immediately starts playing the added clip from the beginning.
	template <typename AnimID>
	void addClip(AnimID id, const AnimationClip& clip, bool playNow = false);

	// Plays the specified clip forward (from frame 0 to frameCount - 1).
	// Does not restart if already playing forward unless resetIfSame is true.
	template <typename AnimID>
	void play(AnimID id, bool resetIfSame = false);

	// Plays the specified clip in reverse (from frameCount - 1 down to 0).
	// Does not restart if already playing in reverse unless resetIfSame is true.
	template <typename AnimID>
	void playReversed(AnimID id, bool resetIfSame = false);

	// Returns the enum ID of the currently active clip. Asserts that a clip is set.
	template <typename AnimID>
	AnimID getCurrentClipID() const;

	// Pauses animation playback at the current frame.
	void pause();

	// Resumes animation playback from the current frame.
	void resume();

	// Returns true if animation playback is currently paused.
	bool isPaused() const;

	// Advances elapsed time, updates the current frame, and returns the active sf::IntRect.
	sf::IntRect update(sf::Time dt);

	// Returns the current frame index (0-based).
	int getCurrentFrameIndex() const;

	// Returns the current frame rectangle without advancing time.
	sf::IntRect getCurrentFrameRect() const;

	// Returns how long it takes for the current animation clip to end, assuming it doesn't loop.
	// It returns frame duration times frame count.
	sf::Time getCurrentClipDuration() const;

	// Returns true if a non-looping clip has reached its final frame.
	bool isFinished() const;

	// Returns true if the current clip is set to loop.
	bool isLooping() const;

	// Returns true if the current clip is playing in reverse.
	bool isReversed() const;

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/

	// Size of a single frame on the sprite sheet, in pixels.
	sf::Vector2i mFrameSize{ 0, 0 };
	// Map of clip enum IDs (cast to int) to their AnimationClip definitions.
	std::unordered_map<int, AnimationClip> mClips;

	// Key of the currently active clip, or -1 if none is set.
	int mCurrentClip = -1;
	// Index of the currently displayed frame (0-based).
	int mCurrentFrame = 0;

	// Accumulated time within the current frame.
	sf::Time mElapsedTime = sf::Time::Zero;
	// True once a non-looping clip reaches its final frame.
	bool mFinished = false;
	// True while playback is paused.
	bool mIsPaused = false;
	// True when playing the current clip backwards (from last frame to 0).
	bool mIsReversed = false;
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

	if (mCurrentClip == key && !mIsReversed && !resetIfSame)
	{
		mIsPaused = false;
		return;
	}

	mCurrentClip = key;
	mCurrentFrame = 0;
	mElapsedTime = sf::Time::Zero;
	mFinished = false;
	mIsPaused = false;
	mIsReversed = false;
}

template <typename AnimID>
void AnimationComponent::playReversed(AnimID id, bool resetIfSame)
{
	static_assert(std::is_enum_v<AnimID>, "AnimationComponent::playReversed requires an enum type.");
	int key = static_cast<int>(id);

	auto it = mClips.find(key);
	if (it == mClips.end())
		return;

	if (mCurrentClip == key && mIsReversed && !resetIfSame)
	{
		mIsPaused = false;
		return;
	}

	mCurrentClip = key;
	mCurrentFrame = it->second.frameCount - 1;
	mElapsedTime = sf::Time::Zero;
	mFinished = false;
	mIsPaused = false;
	mIsReversed = true;
}

template <typename AnimID>
AnimID AnimationComponent::getCurrentClipID() const
{
	static_assert(std::is_enum_v<AnimID>, "AnimationComponent::getCurrentClipID requires an enum type.");
	assert(mCurrentClip >= 0 && "No current clip found.");
	return static_cast<AnimID>(mCurrentClip);
}
