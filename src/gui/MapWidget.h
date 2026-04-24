#pragma once

#include <QWidget>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <QLineEdit>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "models/DataModels.h"

class StationDot : public QObject, public QGraphicsEllipseItem {
    Q_OBJECT
public:
    StationDot(int id, const QString& tip, QGraphicsItem* parent = nullptr);
    signals:
        void clicked(int id);
protected:
    void mousePressEvent(QGraphicsSceneMouseEvent* e) override;
private:
    int m_id;
};

class MapWidget : public QWidget {
    Q_OBJECT
public:
    explicit MapWidget(QWidget* parent = nullptr);
    void showStations(const std::vector<Station>& stations);

    signals:
        void stationClicked(int id);

private slots:
    void onSearch();

protected:
    bool eventFilter(QObject* obj, QEvent* event) override;

private:
    void drawBackground();
    QPointF toScene(double lat, double lon) const;

    QGraphicsScene* m_scene      = nullptr;
    QGraphicsView*  m_view       = nullptr;
    QLineEdit*      m_searchEdit = nullptr;

    static constexpr double LAT_MIN = 49.0, LAT_MAX = 54.9;
    static constexpr double LON_MIN = 14.1, LON_MAX = 24.2;
    static constexpr double W = 680.0, H = 480.0;
};
