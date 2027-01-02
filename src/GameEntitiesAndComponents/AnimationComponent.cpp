#include "AnimationComponent.h"
#include "Debug.h"

AnimationClip::AnimationClip(int row, int frameCount, sf::Time frameDuration, bool loop)
	: row(row)
	, frameCount(frameCount)
	, frameDuration(frameDuration)
	, isLooping(loop)
{
	assert(frameCount > 0 && "Frame count can't be non-positive.");
	assert(frameDuration > sf::Time::Zero && "Frame duration can't be non-positive.");
}

sf::Time AnimationClip::getClipDuration() const
{
	return frameDuration * static_cast<float>(frameCount);
}

AnimationComponent::AnimationComponent(sf::Vector2i frameSize)
	: mFrameSize(frameSize)
{
}

void AnimationComponent::pause()
{
	mIsPaused = true;
}

void AnimationComponent::resume()
{
	mIsPaused = false;
}

bool AnimationComponent::isPaused() const
{
	return mIsPaused;
}

sf::IntRect AnimationComponent::update(sf::Time dt)
{
	if (mCurrentClip < 0)
	{
#ifdef _DEBUG

		DEBUG_LOG_ONCE("Object doesn't have a clip");

#endif // _DEBUG

		return sf::IntRect();
	}

	if (mIsPaused || mFinished)
		return getCurrentFrameRect();

	auto it = mClips.find(mCurrentClip);
	if (it == mClips.end())
		return sf::IntRect();

	const AnimationClip& clip = it->second;
	if (clip.frameDuration <= sf::Time::Zero)
		return getCurrentFrameRect();

	mElapsedTime += dt;

	while (mElapsedTime >= clip.frameDuration)
	{
		mElapsedTime -= clip.frameDuration;

		if (mIsReversed)
		{
			if (mCurrentFrame > 0)
			{
				--mCurrentFrame;
			}
			else if (clip.isLooping)
			{
				mCurrentFrame = clip.frameCount - 1;
			}
			else
			{
				mFinished = true;
				break;
			}
		}
		else
		{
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
	}

	return getCurrentFrameRect();
}

int AnimationComponent::getCurrentFrameIndex() const
{
	return mCurrentFrame;
}

sf::IntRect AnimationComponent::getCurrentFrameRect() const
{
	if (mCurrentClip < 0)
	{
#ifdef _DEBUG

		DEBUG_LOG_ONCE("Object doesn't have a clip");

#endif // _DEBUG

		return sf::IntRect();
	}

	auto it = mClips.find(mCurrentClip);
	if (it == mClips.end())
		return sf::IntRect();

	const AnimationClip& clip = it->second;
	int left = mCurrentFrame * mFrameSize.x;
	int top = clip.row * mFrameSize.y;

	return sf::IntRect({ left, top }, { mFrameSize.x, mFrameSize.y });
}

sf::Time AnimationComponent::getCurrentClipDuration() const
{
	return mCurrentClip >= 0 ? mClips.at(mCurrentClip).getClipDuration() : sf::Time::Zero;
}

bool AnimationComponent::isFinished() const
{
	return mFinished;
}

bool AnimationComponent::isLooping() const
{
	return mClips.at(mCurrentClip).isLooping;
}

bool AnimationComponent::isReversed() const
{
	return mIsReversed;
}
