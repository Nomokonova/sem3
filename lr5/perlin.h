#pragma once
#include <random>

class PerlinNoise {
private:
    int permutation [512];
    double smooth(double t) const;
    double medium(double a, double b, double t) const;
    double gradient(int hash, double x, double y) const;

public:
    PerlinNoise(unsigned int seed = std::random_device{}());
    double noise(double x, double y) const;
};