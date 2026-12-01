//#include "NuTeSuparaFrateUI.h"
//#include "BoardWidget.h"
//
//#include <QVBoxLayout>
//
//NuTeSuparaFrateUI::NuTeSuparaFrateUI(QWidget* parent)
//    : QMainWindow(parent)
//{
//    ui.setupUi(this);
//
//    auto* boardLayout = new QVBoxLayout(ui.boardContainer);
//    boardLayout->setContentsMargins(0, 0, 0, 0);
//
//    auto* boardWidget = new BoardWidget(ui.boardContainer);
//    boardLayout->addWidget(boardWidget);
//}
//
//NuTeSuparaFrateUI::~NuTeSuparaFrateUI()
//{}

#include "NuTeSuparaFrateUI.h"
#include "BoardWidget.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QDebug>
#include <QSizePolicy>

#include "NuTeSuparaFrateUI.h"
#include "BoardWidget.h"

#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QSizePolicy>
#include <QDebug>

NuTeSuparaFrateUI::NuTeSuparaFrateUI(QWidget* parent)
    : QMainWindow(parent)
{
    ui.setupUi(this);

    auto* mainLayout = new QHBoxLayout(ui.centralWidget);
    mainLayout->setContentsMargins(10, 10, 10, 10);

    auto* boardWidget = new BoardWidget(ui.centralWidget);
    boardWidget->setMinimumSize(500, 500);
    boardWidget->setSizePolicy(
        QSizePolicy::Expanding,
        QSizePolicy::Expanding
    );

    boardWidget->setStyleSheet("background-color: white;");

    mainLayout->addWidget(boardWidget, 3);

    setMinimumSize(900, 650);
}

NuTeSuparaFrateUI::~NuTeSuparaFrateUI()
{}
