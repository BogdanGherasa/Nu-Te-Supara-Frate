#pragma once

#include "BoardConstants.h"

// Interfață pentru generatorul de zaruri.
// Permite injectarea unui zar fals (mock) în teste.
class IDice
{
public:
    virtual ~IDice() = default;

    // Returnează o valoare între kMinDiceValue și kMaxDiceValue (inclusiv).
    virtual int Roll() = 0;
};
