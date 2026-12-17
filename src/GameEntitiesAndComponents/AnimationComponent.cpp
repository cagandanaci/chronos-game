#include "AnimationComponent.h"

#include <iostream>

AnimationClip::AnimationClip(int row, int frameCount, sf::Time frameDuration, bool loop)
	: row(row)
	, frameCount(frameCount)
	, frameDuration(frameDuration)
	, isLooping(loop)
{
	assert(frameCount > 0 && "Frame count can't be non-positive.");
	assert(frameDuration > sf::Time::Zero && "Frame duration can't be non-positive.");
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
	if (!mHasCurrentClip)
	{
		std::cerr << "Object doesn't have a clip" << std::endl;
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

int AnimationComponent::getCurrentFrameIndex() const
{
	return mCurrentFrame;
}

sf::IntRect AnimationComponent::getCurrentFrameRect() const
{
	if (!mHasCurrentClip)
	{
		std::cerr << "Object doesn't have a clip" << std::endl;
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

bool AnimationComponent::isFinished() const
{
	return mFinished;
}

bool AnimationComponent::isLooping() const
{
	return mClips.at(mCurrentClip).isLooping;
}