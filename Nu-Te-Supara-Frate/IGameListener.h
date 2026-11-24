#pragma once

#include "EColor.h"
#include "PieceId.h"

// Interfață Observer — primește notificări despre evenimentele din joc.
// Clasa de UI implementează această interfață și apelează doar IGame.
class IGameListener
{
public:
    virtual ~IGameListener() = default;

    // Zarurile au fost aruncate; diceValue este rezultatul.
    virtual void OnDiceRolled(EColor player, int diceValue) = 0;

    // Un pion a fost mutat pe tablă.
    virtual void OnPieceMoved(PieceId id, int newProgress) = 0;

    // Un pion adversar a fost capturat și trimis înapoi în bază.
    virtual void OnPieceCaptured(PieceId capturedId) = 0;

    // Rândul a trecut la alt jucător.
    virtual void OnTurnChanged(EColor newPlayer) = 0;

    // Jocul s-a terminat; winner este câștigătorul.
    virtual void OnGameOver(EColor winner) = 0;
};
