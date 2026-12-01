
#pragma once

#include <QWidget>
#include <QPainter>
#include <QPointF>
#include <QMouseEvent>
#include <array>

class BoardWidget : public QWidget
{
    Q_OBJECT

public:
    explicit BoardWidget(QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;

private:
    // Desenarea tablei
    void drawBoard(QPainter& painter);
    void drawTrack(QPainter& painter);

    // Desenarea pionilor
    void drawPawns(QPainter& painter);
    void drawBasePawns(
        QPainter& painter,
        int row,
        int col,
        const QColor& color,
        int firstPawnId
    );

    // Initializarea pozitiilor
    void initializeTrackPositions();

    // Calcularea pozitiilor
    QPointF trackPosition(int square) const;

    // Pozitiile celor 40 de casute
    std::array<QPointF, 40> m_trackPositions;

    // Selectia pionului
    int m_selectedPawn = -1;
};

