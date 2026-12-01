//#include "BoardWidget.h"
//
//#include <QPaintEvent>
//#include <QMouseEvent>
//#include <QColor>
//#include <QPen>
//#include <QBrush>
//#include <QRectF>
//#include <QPoint>
//#include <QPolygonF>
//#include <QtMath>
//#include <QLineF>
//#include <QFont>
//#include <QDebug>
//#include <cstdlib>
//
//namespace
//{
//    const QColor red(220, 40, 40);
//    const QColor green(40, 170, 70);
//    const QColor blue(40, 100, 220);
//    const QColor yellow(245, 210, 40);
//
//    constexpr int BOARD_SIZE = 15;
//}
//
//BoardWidget::BoardWidget(QWidget* parent)
//    : QWidget(parent)
//{
//    setMinimumSize(500, 500);
//    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
//
//    initializeTrackPositions();
//}
//
//
//void BoardWidget::initializeTrackPositions()
//{
//    // Coordonatele sunt de forma {row, col}.
//    // Ordinea respecta indicii de start din Logic:
//    // Red = 0, Blue = 10, Green = 20, Yellow = 30.
//
//    const std::array<QPoint, 40> gridPositions = { {
//
//            // Red: index 0 - 9
//            { 6, 2 },
//            { 6, 3 },
//            { 6, 4 },
//            { 6, 5 },
//            { 8, 5 },
//            { 8, 4 },
//            { 8, 3 },
//            { 8, 2 },
//            { 8, 1 },
//            { 6, 1 },
//
//            // Blue: index 10 - 19
//            { 2, 8 },
//            { 3, 8 },
//            { 4, 8 },
//            { 5, 8 },
//            { 5, 6 },
//            { 4, 6 },
//            { 3, 6 },
//            { 2, 6 },
//            { 1, 6 },
//            { 1, 8 },
//
//            // Green: index 20 - 29
//            { 8, 12 },
//            { 8, 11 },
//            { 8, 10 },
//            { 8, 9 },
//            { 6, 9 },
//            { 6, 10 },
//            { 6, 11 },
//            { 6, 12 },
//            { 6, 13 },
//            { 8, 13 },
//
//            // Yellow: index 30 - 39
//            { 12, 6 },
//            { 11, 6 },
//            { 10, 6 },
//            { 9, 6 },
//            { 9, 8 },
//            { 10, 8 },
//            { 11, 8 },
//            { 12, 8 },
//            { 13, 8 },
//            { 13, 6 }
//        } };
//
//    for (int i = 0; i < 40; ++i)
//    {
//        const int row = gridPositions[i].x();
//        const int col = gridPositions[i].y();
//
//        m_trackPositions[i] = QPointF(
//            (col + 0.5) / BOARD_SIZE,
//            (row + 0.5) / BOARD_SIZE
//        );
//    }
//
//    // Verificam daca fiecare pozitie este vecina cu urmatoarea
//    for (int i = 0; i < 40; ++i)
//    {
//        int next = (i + 1) % 40;
//
//        int rowDiff = std::abs(
//            gridPositions[i].x() - gridPositions[next].x()
//        );
//
//        int colDiff = std::abs(
//            gridPositions[i].y() - gridPositions[next].y()
//        );
//
//        if (rowDiff + colDiff != 1)
//        {
//            qDebug() << "Traseu discontinuu intre"
//                << i << "si" << next;
//        }
//    }
//}
//
//
//QPointF BoardWidget::trackPosition(int square) const
//{
//    if (square < 0 || square >= 40)
//        return QPointF(-1, -1);
//
//    const qreal size = qMin(width(), height());
//    const qreal offsetX = (width() - size) / 2.0;
//    const qreal offsetY = (height() - size) / 2.0;
//
//    return QPointF(
//        offsetX + m_trackPositions[square].x() * size,
//        offsetY + m_trackPositions[square].y() * size
//    );
//}
//
//void BoardWidget::paintEvent(QPaintEvent* event)
//{
//    Q_UNUSED(event);
//
//    QPainter painter(this);
//    painter.setRenderHint(QPainter::Antialiasing);
//
//    drawBoard(painter);
//
//    // Afisare temporara a indicilor traseului
//    painter.setPen(Qt::black);
//    painter.setFont(QFont("Arial", 9, QFont::Bold));
//
//    for (int i = 0; i < 40; ++i)
//    {
//        QPointF pos = trackPosition(i);
//
//        painter.drawText(
//            QRectF(pos.x() - 12, pos.y() - 12, 24, 24),
//            Qt::AlignCenter,
//            QString::number(i)
//        );
//    }
//
//    drawPawns(painter);
//}
//
//void BoardWidget::drawBoard(QPainter& painter)
//{
//    painter.save();
//
//    const qreal size = qMin(width(), height());
//    const qreal cell = size / BOARD_SIZE;
//
//    const qreal offsetX = (width() - size) / 2.0;
//    const qreal offsetY = (height() - size) / 2.0;
//
//    painter.translate(offsetX, offsetY);
//
//    painter.fillRect(
//        QRectF(0, 0, size, size),
//        QColor(245, 245, 245)
//    );
//
//    auto drawBase = [&](int x, int y, const QColor& color)
//        {
//            QRectF base(
//                x * cell,
//                y * cell,
//                cell * 6,
//                cell * 6
//            );
//
//            painter.setBrush(color);
//            painter.setPen(QPen(Qt::black, 1.5));
//            painter.drawRect(base);
//
//            QRectF inner(
//                x * cell + cell,
//                y * cell + cell,
//                cell * 4,
//                cell * 4
//            );
//
//            painter.setBrush(Qt::white);
//            painter.drawRoundedRect(inner, 5, 5);
//        };
//
//    // Bazele
//    drawBase(1, 1, red);       // Red - stanga sus
//    drawBase(8, 1, blue);      // Blue - dreapta sus
//    drawBase(1, 8, yellow);    // Yellow - stanga jos
//    drawBase(8, 8, green);     // Green - dreapta jos
//
//    auto drawTrackCell = [&](int row, int col,
//        QColor color = Qt::white)
//        {
//            QRectF square(
//                col * cell,
//                row * cell,
//                cell,
//                cell
//            );
//
//            painter.setBrush(color);
//            painter.setPen(QPen(Qt::black, 1));
//            painter.drawRect(square);
//        };
//
//    // Traseul comun
//    for (int row = 1; row <= 5; ++row)
//    {
//        drawTrackCell(row, 6);
//        drawTrackCell(row, 8);
//    }
//
//    for (int col = 9; col <= 13; ++col)
//    {
//        drawTrackCell(6, col);
//        drawTrackCell(8, col);
//    }
//
//    for (int row = 9; row <= 13; ++row)
//    {
//        drawTrackCell(row, 6);
//        drawTrackCell(row, 8);
//    }
//
//    for (int col = 1; col <= 5; ++col)
//    {
//        drawTrackCell(6, col);
//        drawTrackCell(8, col);
//    }
//
//    // Pozitiile de start
//    drawTrackCell(6, 2, red);
//    drawTrackCell(2, 8, blue);
//    drawTrackCell(8, 12, green);
//    drawTrackCell(12, 6, yellow);
//
//    drawTrackCell(1, 7);
//    drawTrackCell(7, 13);
//    drawTrackCell(13, 7);
//    drawTrackCell(7, 1);
//
//    // Culoarul final Blue - sus
//    for (int row = 2; row <= 5; ++row)
//        drawTrackCell(row, 7, blue);
//
//    // Culoarul final Green - dreapta
//    for (int col = 9; col <= 12; ++col)
//        drawTrackCell(7, col, green);
//
//    // Culoarul final Yellow - jos
//    for (int row = 9; row <= 12; ++row)
//        drawTrackCell(row, 7, yellow);
//
//    // Culoarul final Red - stanga
//    for (int col = 2; col <= 5; ++col)
//        drawTrackCell(7, col, red);
//
//    // Centrul tablei
//    QPolygonF triangle;
//
//    painter.setPen(QPen(Qt::black, 1));
//
//    // Triunghiul de sus - Blue
//    triangle << QPointF(6 * cell, 6 * cell)
//        << QPointF(9 * cell, 6 * cell)
//        << QPointF(7.5 * cell, 7.5 * cell);
//
//    painter.setBrush(blue);
//    painter.drawPolygon(triangle);
//
//    // Triunghiul din dreapta - Green
//    triangle.clear();
//    triangle << QPointF(9 * cell, 6 * cell)
//        << QPointF(9 * cell, 9 * cell)
//        << QPointF(7.5 * cell, 7.5 * cell);
//
//    painter.setBrush(green);
//    painter.drawPolygon(triangle);
//
//    // Triunghiul de jos - Yellow
//    triangle.clear();
//    triangle << QPointF(9 * cell, 9 * cell)
//        << QPointF(6 * cell, 9 * cell)
//        << QPointF(7.5 * cell, 7.5 * cell);
//
//    painter.setBrush(yellow);
//    painter.drawPolygon(triangle);
//
//    // Triunghiul din stanga - Red
//    triangle.clear();
//    triangle << QPointF(6 * cell, 9 * cell)
//        << QPointF(6 * cell, 6 * cell)
//        << QPointF(7.5 * cell, 7.5 * cell);
//
//    painter.setBrush(red);
//    painter.drawPolygon(triangle);
//
//    painter.restore();
//}
//
//void BoardWidget::drawPawns(QPainter& painter)
//{
//    // ID-urile respecta ordinea din EColor.h:
//    // Red = 0, Blue = 1, Green = 2, Yellow = 3
//
//    // Red: 0 - 3
//    drawBasePawns(painter, 1, 1, red, 0);
//
//    // Blue: 4 - 7
//    drawBasePawns(painter, 1, 8, blue, 4);
//
//    // Green: 8 - 11
//    drawBasePawns(painter, 8, 8, green, 8);
//
//    // Yellow: 12 - 15
//    drawBasePawns(painter, 8, 1, yellow, 12);
//}
//
//void BoardWidget::drawBasePawns(
//    QPainter& painter,
//    int row,
//    int col,
//    const QColor& color,
//    int firstPawnId)
//{
//    const qreal size = qMin(width(), height());
//    const qreal cell = size / 15.0;
//
//    const qreal offsetX = (width() - size) / 2.0;
//    const qreal offsetY = (height() - size) / 2.0;
//
//    QRectF inner(
//        offsetX + col * cell + cell,
//        offsetY + row * cell + cell,
//        cell * 4,
//        cell * 4
//    );
//
//    const qreal radius = cell * 0.55;
//
//    const QPointF positions[] = {
//        {
//            inner.left() + inner.width() * 0.28,
//            inner.top() + inner.height() * 0.28
//        },
//        {
//            inner.left() + inner.width() * 0.72,
//            inner.top() + inner.height() * 0.28
//        },
//        {
//            inner.left() + inner.width() * 0.28,
//            inner.top() + inner.height() * 0.72
//        },
//        {
//            inner.left() + inner.width() * 0.72,
//            inner.top() + inner.height() * 0.72
//        }
//    };
//
//    for (int i = 0; i < 4; ++i)
//    {
//        const int pawnId = firstPawnId + i;
//
//        painter.setBrush(color);
//
//        if (m_selectedPawn == pawnId)
//            painter.setPen(QPen(Qt::black, 4));
//        else
//            painter.setPen(QPen(Qt::black, 1.5));
//
//        painter.drawEllipse(positions[i], radius, radius);
//    }
//}
//
//void BoardWidget::mousePressEvent(QMouseEvent* event)
//{
//    const qreal size = qMin(width(), height());
//    const qreal cell = size / 15.0;
//
//    const qreal offsetX = (width() - size) / 2.0;
//    const qreal offsetY = (height() - size) / 2.0;
//
//    const QPointF click = event->position();
//
//    // Anulam selectia anterioara
//    m_selectedPawn = -1;
//
//    // Ordinea bazelor este aceeasi cu EColor.h
//    const QPointF basePositions[] = {
//        { 1, 1 },   // Red
//        { 1, 8 },   // Blue
//        { 8, 8 },   // Green
//        { 8, 1 }    // Yellow
//    };
//
//    for (int baseIndex = 0; baseIndex < 4; ++baseIndex)
//    {
//        const qreal row = basePositions[baseIndex].x();
//        const qreal col = basePositions[baseIndex].y();
//
//        QRectF inner(
//            offsetX + col * cell + cell,
//            offsetY + row * cell + cell,
//            cell * 4,
//            cell * 4
//        );
//
//        const QPointF positions[] = {
//            {
//                inner.left() + inner.width() * 0.28,
//                inner.top() + inner.height() * 0.28
//            },
//            {
//                inner.left() + inner.width() * 0.72,
//                inner.top() + inner.height() * 0.28
//            },
//            {
//                inner.left() + inner.width() * 0.28,
//                inner.top() + inner.height() * 0.72
//            },
//            {
//                inner.left() + inner.width() * 0.72,
//                inner.top() + inner.height() * 0.72
//            }
//        };
//
//        for (int i = 0; i < 4; ++i)
//        {
//            if (QLineF(click, positions[i]).length() < cell * 0.55)
//            {
//                m_selectedPawn = baseIndex * 4 + i;
//                update();
//                return;
//            }
//        }
//    }
//
//    // Redesenam tabla fara selectie daca s-a dat click in afara pionilor
//    update();
//}




#include "BoardWidget.h"

#include <QPaintEvent>
#include <QMouseEvent>
#include <QColor>
#include <QPen>
#include <QBrush>
#include <QRectF>
#include <QPoint>
#include <QPolygonF>
#include <QLineF>
#include <QFont>

namespace
{
    const QColor red(220, 40, 40);
    const QColor green(40, 170, 70);
    const QColor blue(40, 100, 220);
    const QColor yellow(245, 210, 40);

    constexpr int BOARD_SIZE = 13;
    constexpr int TRACK_LENGTH = 40;
}

BoardWidget::BoardWidget(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(500, 500);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    initializeTrackPositions();
}

// ============================================================
// COORDONATELE CELOR 40 DE POZITII
// Coordonatele sunt {row, col}.
// ============================================================

void BoardWidget::initializeTrackPositions()
{
    const std::array<QPoint, TRACK_LENGTH> gridPositions = { {

            // Red: 0 - 9
            { 5, 1 },  // 0
            { 5, 2 },  // 1
            { 5, 3 },  // 2
            { 5, 4 },  // 3
            { 7, 4 },  // 4
            { 7, 3 },  // 5
            { 7, 2 },  // 6
            { 7, 1 },  // 7
            { 7, 0 },  // 8
            { 5, 0 },  // 9

            // Blue: 10 - 19
            { 1, 7 },  // 10
            { 2, 7 },  // 11
            { 3, 7 },  // 12
            { 4, 7 },  // 13
            { 4, 5 },  // 14
            { 3, 5 },  // 15
            { 2, 5 },  // 16
            { 1, 5 },  // 17
            { 0, 5 },  // 18
            { 0, 7 },  // 19

            // Green: 20 - 29
            { 7, 11 }, // 20
            { 7, 10 }, // 21
            { 7, 9 },  // 22
            { 7, 8 },  // 23
            { 5, 8 },  // 24
            { 5, 9 },  // 25
            { 5, 10 }, // 26
            { 5, 11 }, // 27
            { 5, 12 }, // 28
            { 7, 12 }, // 29

            // Yellow: 30 - 39
            { 11, 5 }, // 30
            { 10, 5 }, // 31
            { 9, 5 },  // 32
            { 8, 5 },  // 33
            { 8, 7 },  // 34
            { 9, 7 },  // 35
            { 10, 7 }, // 36
            { 11, 7 }, // 37
            { 12, 7 }, // 38
            { 12, 5 }  // 39
        } };

    for (int i = 0; i < TRACK_LENGTH; ++i)
    {
        const int row = gridPositions[i].x();
        const int col = gridPositions[i].y();

        m_trackPositions[i] = QPointF(
            (col + 0.5) / BOARD_SIZE,
            (row + 0.5) / BOARD_SIZE
        );
    }
}

// ============================================================
// POZITIA UNUI PATRAT DE PE TRASEU
// ============================================================

QPointF BoardWidget::trackPosition(int square) const
{
    if (square < 0 || square >= TRACK_LENGTH)
        return QPointF(-1, -1);

    const qreal size = qMin(width(), height());

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    return QPointF(
        offsetX + m_trackPositions[square].x() * size,
        offsetY + m_trackPositions[square].y() * size
    );
}

// ============================================================
// DESENAREA GENERALA
// ============================================================

void BoardWidget::paintEvent(QPaintEvent* event)
{
    Q_UNUSED(event);

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    drawBoard(painter);

    // Numerotarea celor 40 de pozitii.
    painter.setPen(Qt::black);
    painter.setFont(QFont("Arial", 10, QFont::Bold));

    for (int i = 0; i < TRACK_LENGTH; ++i)
    {
        const QPointF pos = trackPosition(i);

        painter.drawText(
            QRectF(pos.x() - 15, pos.y() - 12, 30, 24),
            Qt::AlignCenter,
            QString::number(i)
        );
    }

    drawPawns(painter);
}

// ============================================================
// DESENAREA TABLEI
// ============================================================

void BoardWidget::drawBoard(QPainter& painter)
{
    painter.save();

    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    painter.translate(offsetX, offsetY);

    painter.fillRect(
        QRectF(0, 0, size, size),
        QColor(245, 245, 245)
    );

    // --------------------------------------------------------
    // Bazele
    // --------------------------------------------------------

    auto drawBase = [&](int col, int row, const QColor& color)
        {
            QRectF base(
                col * cell,
                row * cell,
                cell * 5,
                cell * 5
            );

            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 1.5));
            painter.drawRect(base);

            QRectF inner(
                (col + 1) * cell,
                (row + 1) * cell,
                cell * 4,
                cell * 4
            );

            painter.setBrush(Qt::white);
            painter.setPen(QPen(Qt::black, 1.5));
            painter.drawRoundedRect(inner, 5, 5);
        };

    drawBase(0, 0, red);       // Red - stanga sus
    drawBase(8, 0, blue);      // Blue - dreapta sus
    drawBase(8, 8, green);     // Green - dreapta jos
    drawBase(0, 8, yellow);    // Yellow - stanga jos

    // --------------------------------------------------------
    // Functie pentru desenarea unei celule
    // --------------------------------------------------------

    auto drawCell = [&](int row, int col, const QColor& color)
        {
            QRectF square(
                col * cell,
                row * cell,
                cell,
                cell
            );

            painter.setBrush(color);
            painter.setPen(QPen(Qt::black, 1));
            painter.drawRect(square);
        };

    // --------------------------------------------------------
    // TRASEUL COMUN - 40 DE CELULE
    // --------------------------------------------------------

    // Traseul de sus: coloanele 5 si 7.
    for (int row = 0; row <= 4; ++row)
    {
        drawCell(row, 5, Qt::white);
        drawCell(row, 7, Qt::white);
    }

    // Traseul din stanga: randurile 5 si 7.
    for (int col = 0; col <= 4; ++col)
    {
        drawCell(5, col, Qt::white);
        drawCell(7, col, Qt::white);
    }

    // Traseul din dreapta: randurile 5 si 7.
    for (int col = 8; col <= 12; ++col)
    {
        drawCell(5, col, Qt::white);
        drawCell(7, col, Qt::white);
    }

    // Traseul de jos: coloanele 5 si 7.
    for (int row = 8; row <= 12; ++row)
    {
        drawCell(row, 5, Qt::white);
        drawCell(row, 7, Qt::white);
    }

    // Cele patru celule albe de legatura
    drawCell(0, 6, Qt::white);   // Sus, intre 18 si 19
    drawCell(6, 0, Qt::white);   // Stanga, langa 8
    drawCell(6, 12, Qt::white); // Dreapta, langa 29
    drawCell(12, 6, Qt::white); // Jos, intre 39 si 38

    // --------------------------------------------------------
    // POZITIILE DE START
    // --------------------------------------------------------

    drawCell(5, 1, red);       // 0
    drawCell(1, 7, blue);      // 10
    drawCell(7, 11, green);    // 20
    drawCell(11, 5, yellow);   // 30

    // --------------------------------------------------------
    // CULOARELE FINALE
    // --------------------------------------------------------

    // Red - stanga.
    for (int col = 1; col <= 4; ++col)
        drawCell(6, col, red);

    // Blue - sus.
    for (int row = 1; row <= 4; ++row)
        drawCell(row, 6, blue);

    // Green - dreapta.
    for (int col = 8; col <= 11; ++col)
        drawCell(6, col, green);

    // Yellow - jos.
    for (int row = 8; row <= 11; ++row)
        drawCell(row, 6, yellow);

    // --------------------------------------------------------
    // CENTRUL TABLEI - 3x3
    // --------------------------------------------------------

    QPolygonF triangle;

    painter.setPen(QPen(Qt::black, 1));

    // Triunghiul de sus - Blue.
    triangle << QPointF(5 * cell, 5 * cell)
        << QPointF(8 * cell, 5 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(blue);
    painter.drawPolygon(triangle);

    // Triunghiul din dreapta - Green.
    triangle.clear();

    triangle << QPointF(8 * cell, 5 * cell)
        << QPointF(8 * cell, 8 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(green);
    painter.drawPolygon(triangle);

    // Triunghiul de jos - Yellow.
    triangle.clear();

    triangle << QPointF(8 * cell, 8 * cell)
        << QPointF(5 * cell, 8 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(yellow);
    painter.drawPolygon(triangle);

    // Triunghiul din stanga - Red.
    triangle.clear();

    triangle << QPointF(5 * cell, 8 * cell)
        << QPointF(5 * cell, 5 * cell)
        << QPointF(6.5 * cell, 6.5 * cell);

    painter.setBrush(red);
    painter.drawPolygon(triangle);

    painter.restore();
}

// ============================================================
// DESENAREA PIONILOR
// ============================================================

void BoardWidget::drawPawns(QPainter& painter)
{
    // Ordinea din EColor.h:
    // Red = 0, Blue = 1, Green = 2, Yellow = 3.

    drawBasePawns(painter, 0, 0, red, 0);
    drawBasePawns(painter, 0, 8, blue, 4);
    drawBasePawns(painter, 8, 8, green, 8);
    drawBasePawns(painter, 8, 0, yellow, 12);
}

// ============================================================
// PIONII DIN BAZE
// ============================================================

void BoardWidget::drawBasePawns(
    QPainter& painter,
    int row,
    int col,
    const QColor& color,
    int firstPawnId)
{
    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    QRectF inner(
        offsetX + (col + 1) * cell,
        offsetY + (row + 1) * cell,
        cell * 4,
        cell * 4
    );

    const qreal radius = cell * 0.55;

    const QPointF positions[] = {
        {
            inner.left() + inner.width() * 0.28,
            inner.top() + inner.height() * 0.28
        },
        {
            inner.left() + inner.width() * 0.72,
            inner.top() + inner.height() * 0.28
        },
        {
            inner.left() + inner.width() * 0.28,
            inner.top() + inner.height() * 0.72
        },
        {
            inner.left() + inner.width() * 0.72,
            inner.top() + inner.height() * 0.72
        }
    };

    for (int i = 0; i < 4; ++i)
    {
        const int pawnId = firstPawnId + i;

        painter.setBrush(color);

        if (m_selectedPawn == pawnId)
            painter.setPen(QPen(Qt::black, 4));
        else
            painter.setPen(QPen(Qt::black, 1.5));

        painter.drawEllipse(positions[i], radius, radius);
    }
}

// ============================================================
// SELECTAREA PIONILOR CU MOUSE-UL
// ============================================================

void BoardWidget::mousePressEvent(QMouseEvent* event)
{
    const qreal size = qMin(width(), height());
    const qreal cell = size / BOARD_SIZE;

    const qreal offsetX = (width() - size) / 2.0;
    const qreal offsetY = (height() - size) / 2.0;

    const QPointF click = event->position();

    m_selectedPawn = -1;

    // Bazele: {row, col}.
    const QPointF basePositions[] = {
        { 0, 0 },   // Red
        { 0, 8 },   // Blue
        { 8, 8 },   // Green
        { 8, 0 }    // Yellow
    };

    for (int baseIndex = 0; baseIndex < 4; ++baseIndex)
    {
        const qreal row = basePositions[baseIndex].x();
        const qreal col = basePositions[baseIndex].y();

        QRectF inner(
            offsetX + (col + 1) * cell,
            offsetY + (row + 1) * cell,
            cell * 4,
            cell * 4
        );

        const QPointF positions[] = {
            {
                inner.left() + inner.width() * 0.28,
                inner.top() + inner.height() * 0.28
            },
            {
                inner.left() + inner.width() * 0.72,
                inner.top() + inner.height() * 0.28
            },
            {
                inner.left() + inner.width() * 0.28,
                inner.top() + inner.height() * 0.72
            },
            {
                inner.left() + inner.width() * 0.72,
                inner.top() + inner.height() * 0.72
            }
        };

        for (int i = 0; i < 4; ++i)
        {
            if (QLineF(click, positions[i]).length() < cell * 0.55)
            {
                m_selectedPawn = baseIndex * 4 + i;
                update();
                return;
            }
        }
    }

    update();
}

