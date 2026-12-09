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

class AnimationComponent
{
public:
	explicit AnimationComponent(sf::Vector2i frameSize)
		: mFrameSize(frameSize)
	{
	}

	// Adds a new animation clip mapped to an entity-specific enum ID.
	template <typename AnimID>
	void addClip(AnimID id, const AnimationClip& clip)
	{
		static_assert(std::is_enum_v<AnimID>, "AnimationComponent::addClip requires an enum type.");
		int key = static_cast<int>(id);
		mClips[key] = clip;

		if (!mHasCurrentClip)
		{
			play(id, true);
		}
	}

	// Plays the specified clip (does not restart if already playing unless resetIfSame is true).
	template <typename AnimID>
	void play(AnimID id, bool resetIfSame = false)
	{
		static_assert(std::is_enum_v<AnimID>, "AnimationComponent::play requires an enum type.");
		int key = static_cast<int>(id);

		if (mClips.find(key) == mClips.end())
			return;

		if (mHasCurrentClip && mCurrentClip == key && !resetIfSame)
		{
			mIsPaused = false;
			return;
		}

		mCurrentClip = key;
		mHasCurrentClip = true;
		mCurrentFrame = 0;
		mElapsedTime = sf::Time::Zero;
		mFinished = false;
		mIsPaused = false;
	}

	template <typename AnimID>
	AnimID getCurrentClipID() const
	{
		static_assert(std::is_enum_v<AnimID>, "AnimationComponent::getCurrentClipID requires an enum type.");
		return static_cast<AnimID>(mCurrentClip);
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

private:
	/*==================================================================
	*							MEMBER DATA
	*=================================================================*/
	sf::Vector2i mFrameSize{ 0, 0 };
	std::unordered_map<int, AnimationClip> mClips;

	int mCurrentClip = -1;
	bool mHasCurrentClip = false;
	int mCurrentFrame = 0;

	sf::Time mElapsedTime = sf::Time::Zero;
	bool mFinished = false;
	bool mIsPaused = false;
};