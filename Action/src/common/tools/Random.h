#pragma once

#include <random>

class RandomGen
{
public:
    static std::mt19937& getEngine()
    {
        static std::random_device rd;
        static std::mt19937 gen(rd());
        return gen;
    }

    static float getRandomFloat()
    {
        std::uniform_real_distribution<float> dist(0.0f, 1.0f);
        return dist(getEngine());
    }

    static int getRandomInt(int min, int max)
    {
        std::uniform_int_distribution<int> dist(min, max);
        return dist(getEngine());
    }
};