#include "Random.h"

namespace
{
	std::mt19937 engine(std::random_device{}());
}

int randomInt(int lower, int upper)
{
	std::uniform_int_distribution<int> dist(lower, upper);

	return dist(engine);
}

float randomFloat(float lower, float upper)
{
	std::uniform_real_distribution<float> dist(lower, upper);

	return dist(engine);
}