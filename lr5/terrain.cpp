#include "terrain.h"

//море
char Water::getSymbol() const {
    return '~';
}
std::string Water::getName() const {
    return "Море";
}

//лес
char Forest::getSymbol() const {
    return '#';
}
std::string Forest::getName() const {
    return "Лес";
}

//горы
char Mountain::getSymbol() const {
    return '^';
};
std::string Mountain::getName() const {
    return "Горы";
}
//пустыня
char Desert::getSymbol() const{
    return '.';
}
std::string Desert::getName() const {
    return "Пустыня";
}

//равнина
char Plain::getSymbol() const {
    return '-';
}
std::string Plain::getName() const{
    return "Равнина";
}

