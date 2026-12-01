#pragma once

#include <QtWidgets/QMainWindow>
#include <memory>

#include "ui_NuTeSuparaFrateUI.h"

#include "EColor.h"

class QStackedWidget;
class QLabel;
class Game;

class NuTeSuparaFrateUI : public QMainWindow
{
    Q_OBJECT

public:
    NuTeSuparaFrateUI(QWidget* parent = nullptr);
    ~NuTeSuparaFrateUI();

    int selectedPlayerCount() const;

private:
    Ui::NuTeSuparaFrateUIClass ui;

    QStackedWidget* m_pages = nullptr;
    QLabel* m_gameInfoLabel = nullptr;

    std::unique_ptr<Game> m_game;

    int m_selectedPlayerCount = 2;

    void createStartMenu();
    void startGame();

    QString colorToString(EColor color) const;
};
