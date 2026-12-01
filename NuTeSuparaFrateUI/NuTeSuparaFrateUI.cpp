
#include "NuTeSuparaFrateUI.h"
#include "BoardWidget.h"
#include "Game.h"
#include "EColor.h"

#include <QStackedWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QButtonGroup>
#include <QSizePolicy>
#include <QMessageBox>

#include <exception>

NuTeSuparaFrateUI::NuTeSuparaFrateUI(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    setWindowTitle("Nu te supara, frate!");
    setMinimumSize(900, 650);

    m_pages = new QStackedWidget(ui.centralWidget);

    auto* mainLayout = new QVBoxLayout(ui.centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->addWidget(m_pages);

    createStartMenu();
}

NuTeSuparaFrateUI::~NuTeSuparaFrateUI() = default;

// ============================================================
// MENIUL PRINCIPAL
// ============================================================

void NuTeSuparaFrateUI::createStartMenu()
{
    auto* menuPage = new QWidget();

    menuPage->setStyleSheet(
        "QWidget { background-color: #20232A; }"
    );

    auto* layout = new QVBoxLayout(menuPage);

    layout->setContentsMargins(50, 40, 50, 40);
    layout->setSpacing(25);

    auto* title = new QLabel("NU TE SUPARA, FRATE!");
    title->setAlignment(Qt::AlignCenter);

    title->setStyleSheet(
        "color: white;"
        "font-size: 34px;"
        "font-weight: bold;"
    );

    layout->addStretch();
    layout->addWidget(title);

    auto* subtitle = new QLabel("Alege numarul de jucatori");
    subtitle->setAlignment(Qt::AlignCenter);

    subtitle->setStyleSheet(
        "color: #CCCCCC;"
        "font-size: 20px;"
    );

    layout->addWidget(subtitle);

    auto* playerLayout = new QHBoxLayout();
    playerLayout->setSpacing(20);

    auto* playerGroup = new QButtonGroup(menuPage);
    playerGroup->setExclusive(true);

    for (int i = 2; i <= 4; ++i)
    {
        auto* button = new QPushButton(
            QString::number(i) + " JUCATORI"
        );

        button->setCheckable(true);
        button->setMinimumSize(150, 100);

        button->setStyleSheet(
            "QPushButton {"
            "background-color: #3A3F4B;"
            "color: white;"
            "border: 2px solid #555B68;"
            "border-radius: 12px;"
            "font-size: 18px;"
            "font-weight: bold;"
            "}"
            "QPushButton:checked {"
            "background-color: #2878D0;"
            "border: 3px solid white;"
            "}"
            "QPushButton:hover {"
            "background-color: #4B5362;"
            "}"
        );

        playerGroup->addButton(button, i);
        playerLayout->addWidget(button);

        if (i == 2)
            button->setChecked(true);
    }

    connect(
        playerGroup,
        &QButtonGroup::idClicked,
        this,
        [this](int playerCount)
        {
            m_selectedPlayerCount = playerCount;
        }
    );

    layout->addLayout(playerLayout);

    auto* startButton = new QPushButton("START JOC");
    startButton->setMinimumSize(220, 60);

    startButton->setStyleSheet(
        "QPushButton {"
        "background-color: #27AE60;"
        "color: white;"
        "border: none;"
        "border-radius: 10px;"
        "font-size: 20px;"
        "font-weight: bold;"
        "}"
        "QPushButton:hover {"
        "background-color: #219653;"
        "}"
        "QPushButton:pressed {"
        "background-color: #196F3D;"
        "}"
    );

    layout->addWidget(startButton, 0, Qt::AlignHCenter);
    layout->addStretch();

    connect(
        startButton,
        &QPushButton::clicked,
        this,
        &NuTeSuparaFrateUI::startGame
    );

    m_pages->addWidget(menuPage);
    m_pages->setCurrentWidget(menuPage);
}

// ============================================================
// INITIALIZAREA JOCULUI
// ============================================================

void NuTeSuparaFrateUI::startGame()
{
    try
    {
        // Cream obiectul concret Game.
        m_game = std::make_unique<Game>();

        // Initializam jocul cu numarul ales din meniu.
        m_game->Start(m_selectedPlayerCount);

        // Cream pagina jocului.
        auto* gamePage = new QWidget();

        auto* mainLayout = new QHBoxLayout(gamePage);
        mainLayout->setContentsMargins(15, 15, 15, 15);
        mainLayout->setSpacing(20);

        // Tabla.
        auto* boardWidget = new BoardWidget();

        boardWidget->setMinimumSize(500, 500);
        boardWidget->setSizePolicy(
            QSizePolicy::Expanding,
            QSizePolicy::Expanding
        );

        mainLayout->addWidget(boardWidget, 3);

        // Panoul din dreapta.
        auto* infoPanel = new QWidget();
        infoPanel->setMinimumWidth(220);
        infoPanel->setMaximumWidth(300);

        infoPanel->setStyleSheet(
            "background-color: #20232A;"
            "border-radius: 10px;"
        );

        auto* infoLayout = new QVBoxLayout(infoPanel);
        infoLayout->setContentsMargins(15, 20, 15, 20);
        infoLayout->setSpacing(15);

        auto* infoTitle = new QLabel("INFORMATII JOC");
        infoTitle->setAlignment(Qt::AlignCenter);

        infoTitle->setStyleSheet(
            "color: white;"
            "font-size: 20px;"
            "font-weight: bold;"
        );

        infoLayout->addWidget(infoTitle);

        // Afisarea numarului de jucatori.
        auto* countLabel = new QLabel(
            QString("Numar jucatori: %1")
            .arg(m_game->GetPlayers().size())
        );

        countLabel->setStyleSheet(
            "color: white;"
            "font-size: 15px;"
        );

        infoLayout->addWidget(countLabel);

        // Lista jucatorilor activi.
        auto* playersTitle = new QLabel("Jucatori:");
        playersTitle->setStyleSheet(
            "color: white;"
            "font-size: 17px;"
            "font-weight: bold;"
        );

        infoLayout->addWidget(playersTitle);

        const auto players = m_game->GetPlayers();

        for (const EColor color : players)
        {
            auto* playerLabel = new QLabel(
                colorToString(color)
            );

            playerLabel->setStyleSheet(
                "color: white;"
                "font-size: 16px;"
                "padding: 5px;"
            );

            infoLayout->addWidget(playerLabel);
        }

        // Jucatorul curent.
        m_gameInfoLabel = new QLabel(
            "Jucator curent: " +
            colorToString(m_game->GetCurrentPlayer())
        );

        m_gameInfoLabel->setWordWrap(true);

        m_gameInfoLabel->setStyleSheet(
            "color: #58D68D;"
            "font-size: 16px;"
            "font-weight: bold;"
            "padding: 10px;"
        );

        infoLayout->addWidget(m_gameInfoLabel);

        infoLayout->addStretch();

        mainLayout->addWidget(infoPanel, 1);

        // Adaugam si afisam pagina jocului.
        m_pages->addWidget(gamePage);
        m_pages->setCurrentWidget(gamePage);

        resize(1100, 850);
    }
    catch (const std::exception& e)
    {
        QMessageBox::critical(
            this,
            "Eroare la pornirea jocului",
            QString::fromUtf8(e.what())
        );

        m_game.reset();
    }
}

// ============================================================
// CONVERSIA CULORILOR IN TEXT
// ============================================================

QString NuTeSuparaFrateUI::colorToString(EColor color) const
{
    switch (color)
    {
    case EColor::Red:
        return "Rosu";

    case EColor::Blue:
        return "Albastru";

    case EColor::Green:
        return "Verde";

    case EColor::Yellow:
        return "Galben";

    default:
        return "Necunoscut";
    }
}

// ============================================================
// NUMARUL DE JUCATORI SELECTAT
// ============================================================

int NuTeSuparaFrateUI::selectedPlayerCount() const
{
    return m_selectedPlayerCount;
}
