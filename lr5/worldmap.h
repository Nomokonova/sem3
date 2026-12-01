#pragma once
#include <vector>
#include <memory>
#include "terrain.h"
#include "perlin.h"

class WorldMap {
private:
    int width = 0;
    int height = 0;
    double scale = 0.1; //масштаб шума Перлина
    PerlinNoise perlin; //для вычисления шума
    std::vector<std::vector<std::unique_ptr<Terrain>>> map;
    std::unique_ptr<Terrain> createTerrain(double value) const;

public:
    void generate(int width, int height);
    void print() const;
    void printLegend() const;
    bool isEmpty() const;
};