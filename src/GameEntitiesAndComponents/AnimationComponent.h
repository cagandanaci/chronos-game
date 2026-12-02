#pragma once

struct AnimationClip
{
	AnimationClip() = default;

	AnimationClip(int row, int frames, sf::Time frameDuration, bool loop = true)
		: row(row)
		, frameCount(frames)
		, duration(frameDuration)
		, isLooping(loop)
	{
	}

	int row = 0;                        // Row index on the sprite sheet (0-based)
	int frameCount = 1;                 // Total number of frames in the clip
	sf::Time duration = sf::Time::Zero; // Duration per frame
	bool isLooping = true;              // Should the animation loop when finished?
};

template <typename AnimID>
class AnimationComponent
{
public:
	explicit AnimationComponent(sf::Vector2i frameSize)
		: mFrameSize(frameSize)
	{
	}

	// Adds a new animation clip mapped to an entity-specific enum ID.
	void addClip(AnimID id, const AnimationClip& clip)
	{
		mClips[id] = clip;
		if (!mHasCurrentClip)
		{
			play(id, true);
		}
	}

	// Plays the specified clip (does not restart if already playing unless resetIfSame is true).
	void play(AnimID id, bool resetIfSame = false)
	{
		if (mClips.find(id) == mClips.end())
			return;

		if (mHasCurrentClip && mCurrentClip == id && !resetIfSame)
		{
			mIsPaused = false;
			return;
		}

		mCurrentClip = id;
		mHasCurrentClip = true;
		mCurrentFrame = 0;
		mElapsedTime = sf::Time::Zero;
		mFinished = false;
		mIsPaused = false;
	}

	void pause()
	{
		mIsPaused = true;
	}

	void resume()
	{
		mIsPaused = false;
	}

	bool isPaused() const
	{
		return mIsPaused;
	}

	// Advances elapsed time, updates the current frame, and returns the active sf::IntRect.
	sf::IntRect update(sf::Time dt)
	{
		if (!mHasCurrentClip)
			return sf::IntRect();

		if (mIsPaused)
			return getCurrentFrameRect();

		auto it = mClips.find(mCurrentClip);
		if (it == mClips.end())
			return sf::IntRect();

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

	// Returns the current frame rectangle without advancing time.
	sf::IntRect getCurrentFrameRect() const
	{
		if (!mHasCurrentClip)
			return sf::IntRect();

		auto it = mClips.find(mCurrentClip);
		if (it == mClips.end())
			return sf::IntRect();

		const AnimationClip& clip = it->second;
		int left = mCurrentFrame * mFrameSize.x;
		int top = clip.row * mFrameSize.y;

		return sf::IntRect({ left, top }, { mFrameSize.x, mFrameSize.y });
	}

	bool isFinished() const
	{
		return mFinished;
	}

	AnimID getCurrentClipID() const
	{
		return mCurrentClip;
	}

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	sf::Vector2i mFrameSize{ 0, 0 };
	std::unordered_map<AnimID, AnimationClip> mClips;

	AnimID mCurrentClip{};
	bool mHasCurrentClip = false;
	int mCurrentFrame = 0;

	sf::Time mElapsedTime = sf::Time::Zero;
	bool mFinished = false;
	bool mIsPaused = false;
};