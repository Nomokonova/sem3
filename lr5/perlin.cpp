#include "perlin.h"
#include <algorithm>
#include <cmath>

PerlinNoise::PerlinNoise(unsigned int seed) {
    int numbers[256];

    for (int i = 0; i < 256; i++) {
        numbers[i] = i;
    }

    //перемешиваем числа
    std::mt19937 generator(seed);
    std::shuffle(numbers, numbers + 256, generator);

    //дублируем массив
    for (int i = 0; i < 256; i++) {
        permutation[i] = numbers[i];
        permutation[i + 256] = numbers[i];
    }
}

//сглаживание
double PerlinNoise::smooth(double t) const {
    return t * t * (3 - 2 * t);
}

//нахождение промежуточного значения
double PerlinNoise::medium(
    double a, double b, double t
) const {
    return a + (b - a) * t;
}

//вычисление влияния градиента
double PerlinNoise::gradient(
    int hash, double x, double y
) const {
    int direction = hash % 4;
    switch (direction) {
        case 0:
            return x + y;
        case 1:
            return -x + y;
        case 2:
            return x - y;
        case 3:
            return -x - y;
    }
    return 0;
}

//вычисление шума Перлина
double PerlinNoise::noise(double x, double y) const {
    //координаты ячейки вспомогательной сетки
    int cellX = static_cast<int>(std::floor(x));
    int cellY = static_cast<int>(std::floor(y));

    //положение точки внутри ячейки
    double localX = x - cellX;
    double localY = y - cellY;

    //ограничение индексов массива
    cellX = (cellX % 256 + 256) % 256;
    cellY = (cellY % 256 + 256) % 256;

    //коэффициенты сглаживания
    double smoothX = smooth(localX);
    double smoothY = smooth(localY);

    //псевдослучайные числа для четырех углов
    int bottomLeft = permutation[permutation[cellX] + cellY];
    int bottomRight = permutation[permutation[cellX + 1] + cellY];
    int topLeft = permutation[permutation[cellX] + cellY + 1];
    int topRight = permutation[permutation[cellX + 1] + cellY + 1];

    //влияние каждого угла
    double g1 = gradient(bottomLeft, localX, localY);
    double g2 = gradient(bottomRight, localX - 1, localY);
    double g3 = gradient(topLeft, localX, localY - 1);
    double g4 = gradient(topRight, localX - 1, localY - 1);

    //интерполяция по горизонтали
    double bottom = medium(g1, g2, smoothX);
    double top = medium(g3, g4, smoothX);
    //интерполяция по вертикали
    double result = medium(bottom, top, smoothY);

    //приведение результата к диапазону от 0 до 1
    return (result + 1.0) / 2.0;
}