#pragma once

#include <random>

int randomInt(int lower, int upper);

float randomFloat(float lower, float upper);

// Unlike the others, randomEnum returns a number in the range from lower to upper, upper NOT included.
template <typename T>
T randomEnum(T lower, T upper);

// Unlike the others, randomEnum returns a number in the range from lower to upper, upper NOT included.
template <typename T>
T randomEnum(int lower, T upper);

template<typename T>
inline T randomEnum(T lower, T upper)
{
	return randomEnum(static_cast<int>(lower), upper);
}

template<typename T>
inline T randomEnum(int lower, T upper)
{
	return static_cast<T>(randomInt(lower, static_cast<int>(upper) - 1));
}
