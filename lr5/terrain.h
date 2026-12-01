#pragma once

#include <string>

class Terrain {
public:
    virtual char getSymbol() const = 0;
    virtual std::string getName() const = 0;
    virtual ~Terrain() = default;
};

//море
class Water : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
};

//лес
class Forest : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
};

//горы
class Mountain : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
};

//пустыня
class Desert : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
};

//равнина
class Plain : public Terrain {
public:
    char getSymbol() const override;
    std::string getName() const override;
};
