#include "worldmap.h"
#include <iostream>
using namespace std;

unique_ptr<Terrain> WorldMap::createTerrain(
    double value
) const {
    if (value < 0.30) {
        return make_unique<Water>();
    } else if (value < 0.40) {
        return make_unique<Desert>();
    } else if (value < 0.55) {
        return make_unique<Plain>();
    } else if (value < 0.70) {
        return make_unique<Forest>();
    } else {
        return make_unique<Mountain>();
    }
}

void WorldMap::generate(int width, int height) {
    this->width = width;
    this->height = height;

    //новый шум Перлина
    perlin = PerlinNoise();
    map.clear();
    //строки карты
    map.resize(height);

    for (int y = 0; y < height; y++) {
        //клетки строки
        map[y].resize(width);
        for (int x = 0; x < width; x++) {
            //шум для текущей клетки
            double value = perlin.noise(
                x * scale, y * scale
            );
            map[y][x] = createTerrain(value);
        }
    }
}

void WorldMap::print() const {
    if (isEmpty()) {
        cout << "Карта еще не сгенерирована!\n";
        return;
    }
    for (int y = 0; y < height; y++) {
        for (int x = 0; x < width; x++) {
            cout << map[y][x]->getSymbol() << ' ';
        }
        cout << '\n';
    }
}

void WorldMap::printLegend() const {
    Water water;
    Desert desert;
    Plain plain;
    Forest forest;
    Mountain mountain;

    Terrain* terrains[] = {
        &water,
        &desert,
        &plain,
        &forest,
        &mountain
    };

    for (int i = 0; i < 5; i++) {
        cout << terrains[i]->getSymbol() << " - " << terrains[i]->getName() << '\n';
    }
}

bool WorldMap::isEmpty() const {
    return map.empty();
}
