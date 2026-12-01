#pragma once

#include "BoardConstants.h"
#include "EColor.h"
#include "EGameState.h"
#include "EMoveResult.h"
#include "IGameListener.h"
#include "IPiece.h"
#include "PieceId.h"

#include <memory>
#include <optional>
#include <vector>

class IGame
{
public:
    static constexpr int kMinPlayerCount = 2;
    static constexpr int kMaxPlayerCount = BoardConstants::kPlayerCount;

    // Creeaza un joc cu zar real, fara ca interfata grafica sa depinda de clasa Game.
    static std::unique_ptr<IGame> Produce();

    virtual ~IGame() = default;

    // Jucatorii primesc culorile in ordinea din EColor, iar primul la rand este Red.
    virtual void Start(int playerCount) = 0;

    // Permis doar in starea WaitingForRoll. Daca jucatorul nu poate muta niciun pion, randul se incheie.
    virtual int RollDice() = 0;

    // Permis doar in starea WaitingForMove; pieceIndex este un pion al jucatorului curent.
    // O mutare respinsa intoarce motivul si lasa jucatorul sa aleaga alt pion.
    virtual EMoveResult MovePiece(int pieceIndex) = 0;

    virtual EGameState GetState() const = 0;

    virtual EColor GetCurrentPlayer() const = 0;

    virtual std::vector<EColor> GetPlayers() const = 0;

    // Pionii jucatorului curent care pot fi mutati cu zarul aruncat; lista e goala in afara starii WaitingForMove.
    virtual std::vector<int> GetMovablePieces() const = 0;

    virtual std::optional<EColor> GetWinner() const = 0;

    virtual const IPiece& GetPiece(PieceId id) const = 0;

    // Jocul nu detine listenerul; acesta trebuie scos inainte sa fie distrus.
    virtual void AddListener(IGameListener* listener) = 0;

    virtual void RemoveListener(IGameListener* listener) = 0;
};
