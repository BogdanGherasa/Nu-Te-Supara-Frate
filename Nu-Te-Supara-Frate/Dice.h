#pragma once

#include "IDice.h"

#include <random>

// Implementarea zarului real, cu generator pseudo-random.
class Dice : public IDice
{
public:
    // Constructor implicit — seed aleatoriu.
    Dice();

    // Constructor cu seed explicit, pentru teste deterministe.
    explicit Dice(unsigned int seed);

    int Roll() override;

private:
    std::mt19937 m_engine;
    std::uniform_int_distribution<int> m_distribution;
};
