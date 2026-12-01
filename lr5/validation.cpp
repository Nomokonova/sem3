#include "validation.h"
#include <iostream>
#include <string>
#include <sstream>
#include <stdexcept>
using namespace std;

bool validateWidth(int width) {
    return width >= 1 && width <= 100;
}

bool validateHeight(int height) {
    return height >= 1 && height <= 50;
}

bool validateMenuChoice(int choice) {
    return choice >= 0 && choice <= 3;
}

int readInt() {
    string input;
    int value;
    char extra;

    while (true) {
        if (!getline(std::cin, input)) {
            throw runtime_error("Ввод завершен");
        }
        istringstream stream(input);
        if (stream >> value && !(stream >> extra)) {
            return value;
        }
        cout << "Введите целое число: ";
    }
}