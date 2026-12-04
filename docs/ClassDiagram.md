# Class Diagram – Nu te supăra, frate!

> **Legendă culori:**
> - **Galben / Portocaliu** — API-ul public al logicii (interfețe, enum-uri, `PieceId`)
> - **Implicit** — Implementările concrete din Logică și UI

```mermaid
classDiagram
    direction TB

    %% ===== API (Interfete, Enum-uri, Structuri) =====
    class IGame {
        <<interface>>
        +kMinPlayerCount : int$
        +kMaxPlayerCount : int$
        +Produce()$ unique_ptr~IGame~
        +Start(int playerCount) void*
        +RollDice() int*
        +MovePiece(int pieceIndex) EMoveResult*
        +GetState() EGameState*
        +GetCurrentPlayer() EColor*
        +GetPlayers() vector~EColor~*
        +GetMovablePieces() vector~int~*
        +GetWinner() optional~EColor~*
        +GetPiece(PieceId id) const IPiece&*
        +AddListener(IGameListener* listener) void*
        +RemoveListener(IGameListener* listener) void*
    }

    class IGameListener {
        <<interface>>
        +OnDiceRolled(EColor player, int diceValue) void*
        +OnPieceMoved(PieceId id, int newProgress) void*
        +OnPieceCaptured(PieceId capturedId) void*
        +OnTurnChanged(EColor newPlayer) void*
        +OnGameOver(EColor winner) void*
    }

    class IDice {
        <<interface>>
        +Roll() int*
    }

    class IBoard {
        <<interface>>
        +GetPiece(PieceId id) const IPiece&*
        +CheckMove(PieceId id, int diceValue) EMoveResult*
        +MovePiece(PieceId id, int diceValue) EMoveResult*
        +GetMovablePieces(EColor color, int diceValue) vector~int~*
        +AreAllPiecesHome(EColor color) bool*
        +GetLastCapturedPiece() optional~PieceId~*
        +Reset() void*
    }

    class IPiece {
        <<interface>>
        +GetColor() EColor*
        +GetIndex() int*
        +GetState() EPieceState*
        +GetProgress() int*
        +GetTrackSquare() int*
        +GetHomeSquare() int*
    }

    class PieceId {
        <<struct>>
        +color : EColor
        +index : int
    }

    class EColor {
        <<enumeration>>
        Red
        Blue
        Green
        Yellow
    }

    class EGameState {
        <<enumeration>>
        NotStarted
        WaitingForRoll
        WaitingForMove
        Finished
    }

    class EPieceState {
        <<enumeration>>
        InBase
        OnTrack
        InHome
    }

    class EMoveResult {
        <<enumeration>>
        Moved
        Captured
        InvalidPieceId
        InvalidDiceValue
        NeedsSixToLeaveBase
        BlockedByOwnPiece
        OvershootsHome
    }

    %% ===== Implementari (Logica) =====
    class Game {
        -m_dice : shared_ptr~IDice~
        -m_board : Board
        -m_players : vector~EColor~
        -m_currentPlayerIndex : size_t
        -m_state : EGameState
        -m_diceValue : int
        -m_winner : optional~EColor~
        -m_listeners : vector~IGameListener*~
        +Game(shared_ptr~IDice~ dice)
        +Start(int playerCount) void
        +RollDice() int
        +MovePiece(int pieceIndex) EMoveResult
        +GetState() EGameState
        +GetCurrentPlayer() EColor
        +GetPlayers() vector~EColor~
        +GetMovablePieces() vector~int~
        +GetWinner() optional~EColor~
        +GetPiece(PieceId id) const IPiece&
        +AddListener(IGameListener* listener) void
        +RemoveListener(IGameListener* listener) void
    }

    class Board {
        -m_pieces : vector~Piece~
        -m_lastCapturedPiece : optional~PieceId~
        +GetPiece(PieceId id) const IPiece&
        +CheckMove(PieceId id, int diceValue) EMoveResult
        +MovePiece(PieceId id, int diceValue) EMoveResult
        +GetMovablePieces(EColor color, int diceValue) vector~int~
        +AreAllPiecesHome(EColor color) bool
        +GetLastCapturedPiece() optional~PieceId~
        +Reset() void
    }

    class Piece {
        -m_color : EColor
        -m_index : int
        -m_progress : int
        +GetColor() EColor
        +GetIndex() int
        +GetState() EPieceState
        +GetProgress() int
        +GetTrackSquare() int
        +GetHomeSquare() int
        +SetProgress(int progress) void
        +ReturnToBase() void
    }

    class Dice {
        -m_engine : mt19937
        -m_distribution : uniform_int_distribution~int~
        +Dice()
        +Dice(unsigned int seed)
        +Roll() int
    }

    %% ===== UI (Qt) =====
    class NuTeSuparaFrateUI {
        -m_boardWidget : BoardWidget*
        -m_game : unique_ptr~IGame~
        -m_selectedPlayerCount : int
        +NuTeSuparaFrateUI(QWidget* parent)
        +OnDiceRolled(EColor player, int diceValue) void
        +OnPieceMoved(PieceId id, int newProgress) void
        +OnPieceCaptured(PieceId capturedId) void
        +OnTurnChanged(EColor newPlayer) void
        +OnGameOver(EColor winner) void
    }

    class BoardWidget {
        -m_trackPositions : array~QPointF, 40~
        -m_game : IGame*
        -m_diceValue : int
        -m_selectedPawn : int
        +BoardWidget(QWidget* parent)
        +setGame(IGame* game) void
        +setDiceValue(int value) void
        #paintEvent(QPaintEvent* event) void
        #mousePressEvent(QMouseEvent* event) void
    }

    %% ===== Relatii =====
    IGame <|.. Game
    IBoard <|.. Board
    IPiece <|.. Piece
    IDice <|.. Dice

    Game *-- Board : contine
    Game o-- IDice : foloseste
    Game o-- "*" IGameListener : notifica
    Board *-- "16" Piece : contine

    Game ..> EGameState
    Game ..> EColor
    Game ..> EMoveResult
    Game ..> PieceId
    Board ..> EMoveResult
    Piece ..> EColor
    Piece ..> EPieceState
    PieceId --> EColor

    NuTeSuparaFrateUI *-- BoardWidget : contine
    NuTeSuparaFrateUI ..> IGame : apeleaza
    IGameListener <|.. NuTeSuparaFrateUI : implementeaza
    BoardWidget ..> IGame : interogheaza
    BoardWidget ..> IPiece : afiseaza
    BoardWidget ..> EMoveResult

    %% ===== Evidentiere API in alta culoare =====
    classDef api fill:#FEF3C7,stroke:#D97706,stroke-width:2px,color:#111827
    class IGame,IGameListener,IDice,IBoard,IPiece,PieceId,EColor,EGameState,EPieceState,EMoveResult api
```
