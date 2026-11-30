#pragma once

struct AnimationClip
{
	AnimationClip() = default;

	AnimationClip(int row, int frames, sf::Time frameDuration, bool loop = true)
		: row(row)
		, frameCount(frames)
		, duration(frameDuration)
		, isLooping(loop)
	{}

	int row = 0;                        // Row index on the sprite sheet
	int frameCount = 1;                 // Total number of frames in the clip
	sf::Time duration = sf::Time::Zero; // Duration per frame
	bool isLooping = true;              // Should the animation loop when finished?
};

template <typename AnimID>
class AnimationComponent
{
public:
	explicit AnimationComponent(sf::Vector2i frameSize);

	// Adds a new animation clip mapped to an entity-specific enum ID.
	// AnimationClip constructor arguments: int row, int frames, sf::Time frameDuration, bool loop = true
	void addClip(AnimID id, const AnimationClip& clip);

	// Plays the specified clip (does not restart the clip if it is already playing, unless resetIfSame is true).
	void play(AnimID id, bool resetIfSame = false);

	// Advances elapsed time, updates the current frame, and returns the active sf::IntRect.
	sf::IntRect update(sf::Time dt);

	// Returns the current frame rectangle without advancing time.
	sf::IntRect getCurrentFrameRect() const;

	bool isFinished() const;

	AnimID getCurrentClipID() const;

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	sf::Vector2i mFrameSize{ 0, 0 };
	std::unordered_map<AnimID, AnimationClip> mClips;

	AnimID mCurrentClip{};
	bool mHasACurrentClip = false;
	int mCurrentFrame = 0;

	sf::Time mElapsedTime = sf::Time::Zero;
	bool mFinished = false;
};

template <typename AnimID>
AnimationComponent<AnimID>::AnimationComponent(sf::Vector2i frameSize)
	: mFrameSize(frameSize)
{
}

template <typename AnimID>
void AnimationComponent<AnimID>::addClip(AnimID id, const AnimationClip& clip)
{
	mClips[id] = clip;
	if (!mHasACurrentClip)
	{
		play(id, true);
	}
}

template <typename AnimID>
void AnimationComponent<AnimID>::play(AnimID id, bool resetIfSame)
{
	assert(mClips.find(id) != mClips.end() && "Could not find the id");

	if (mHasACurrentClip && mCurrentClip == id && !resetIfSame)
		return;

	mCurrentClip = id;
	mHasACurrentClip = true;
	mCurrentFrame = 0;
	mElapsedTime = sf::Time::Zero;
	mFinished = false;
}

template <typename AnimID>
sf::IntRect AnimationComponent<AnimID>::update(sf::Time dt)
{
	if (!mHasACurrentClip)
		return sf::IntRect();

	auto it = mClips.find(mCurrentClip);
	assert(it != mClips.end() && "Could not find the mCurrentClip inside mClips");

	const AnimationClip& clip = it->second;
	if (clip.frameCount <= 1 || clip.duration <= sf::Time::Zero)
		return getCurrentFrameRect();

	mElapsedTime += dt;

	while (mElapsedTime >= clip.duration)
	{
		mElapsedTime -= clip.duration;

		if (mCurrentFrame + 1 < clip.frameCount)
		{
			++mCurrentFrame;
		}
		else if (clip.isLooping)
		{
			mCurrentFrame = 0;
		}
		else
		{
			mFinished = true;
			break;
		}
	}

	return getCurrentFrameRect();
}

template <typename AnimID>
sf::IntRect AnimationComponent<AnimID>::getCurrentFrameRect() const
{
	if (!mHasACurrentClip)
		return sf::IntRect();

	auto it = mClips.find(mCurrentClip);
	assert(it != mClips.end());

	const AnimationClip& clip = it->second;
	int framePosX = mCurrentFrame * mFrameSize.x;
	int framePosY = clip.row * mFrameSize.y;

	return sf::IntRect({ framePosX, framePosY }, { mFrameSize.x, mFrameSize.y });
}

template <typename AnimID>
bool AnimationComponent<AnimID>::isFinished() const
{
	return mFinished;
}

template <typename AnimID>
AnimID AnimationComponent<AnimID>::getCurrentClipID() const
{
	return mCurrentClip;
}