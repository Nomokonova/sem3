#include "worldmap.h"
#include "validation.h"
#include <iostream>
#include <stdexcept>
using namespace std;

int main() {
    WorldMap world;
    int choice;
    int width;
    int height;

    try {
        do {
            cout << "\n      ГЕНЕРАЦИЯ КАРТЫ     \n";
            cout << "1. Сгенерировать новую карту\n";
            cout << "2. Вывести текущую карту\n";
            cout << "3. Вывести обозначения ландшафтов\n";
            cout << "0. Выход\n";
            cout << "Выберите действие: ";

            choice = readInt();

            if (!validateMenuChoice(choice)) {
                cout << "Некорректный пункт меню!\n";
                continue;
            }

            switch (choice) {
                case 1:
                    do {
                        cout << "Введите ширину (1-100): ";
                        width = readInt();

                        if (!validateWidth(width)) {
                            cout << "Некорректная ширина!\n";
                        }
                    } while (!validateWidth(width));

                    do {
                        cout << "Введите высоту (1-50): ";
                        height = readInt();

                        if (!validateHeight(height)) {
                            cout << "Некорректная высота!\n";
                        }
                    } while (!validateHeight(height));
                    world.generate(width, height);
                    cout << "\nКарта сгенерирована!\n";
                    world.print();
                    cout << endl;
                    world.printLegend();
                    break;

                case 2:
                    world.print();
                    break;

                case 3:
                    world.printLegend();
                    break;

                case 0:
                    std::cout << "Завершение программы.\n";
                    break;
            }

        } while (choice != 0);

    } catch (const std::runtime_error& error) {
        std::cout << '\n' << error.what() << '\n';
    }

    return 0;
}