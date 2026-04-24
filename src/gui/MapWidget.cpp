#include "MapWidget.h"
#include <QGraphicsSceneMouseEvent>
#include <QGraphicsTextItem>
#include <QWheelEvent>

StationDot::StationDot(int id, const QString& tip, QGraphicsItem* parent)
    : QGraphicsEllipseItem(-5, -5, 10, 10, parent), m_id(id)
{
    setToolTip(tip);
    setCursor(Qt::PointingHandCursor);
    setBrush(QColor("#2196F3"));
    setPen(QPen(QColor("#ffffff"), 1.5));
    setZValue(10);
}

void StationDot::mousePressEvent(QGraphicsSceneMouseEvent* e) {
    Q_UNUSED(e)
    emit clicked(m_id);
}

MapWidget::MapWidget(QWidget* parent) : QWidget(parent) {
    auto* layout = new QVBoxLayout(this);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    auto* row = new QHBoxLayout();
    m_searchEdit = new QLineEdit();
    m_searchEdit->setPlaceholderText("Szukaj stacji na mapie…");
    auto* btn = new QPushButton("Szukaj");
    row->addWidget(m_searchEdit);
    row->addWidget(btn);
    layout->addLayout(row);

    m_scene = new QGraphicsScene(0, 0, W, H, this);
    m_scene->setBackgroundBrush(QColor("#ddeeff"));

    m_view = new QGraphicsView(m_scene, this);
    m_view->setRenderHint(QPainter::Antialiasing);
    m_view->setDragMode(QGraphicsView::ScrollHandDrag);
    m_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
    m_view->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    m_view->viewport()->installEventFilter(this);
    layout->addWidget(m_view);

    drawBackground();

    connect(btn, &QPushButton::clicked, this, &MapWidget::onSearch);
    connect(m_searchEdit, &QLineEdit::returnPressed, this, &MapWidget::onSearch);
}

QPointF MapWidget::toScene(double lat, double lon) const {
    double x = (lon - LON_MIN) / (LON_MAX - LON_MIN) * W;
    double y = (1.0 - (lat - LAT_MIN) / (LAT_MAX - LAT_MIN)) * H;
    return {x, y};
}

void MapWidget::drawBackground() {
    static const QVector<QPair<double,double>> border = {
        {54.83,18.33},{54.44,19.66},{54.31,19.02},{53.98,14.56},
        {53.55,14.60},{53.27,14.28},{52.92,14.12},{52.65,14.61},
        {51.84,14.72},{51.52,15.00},{50.86,15.00},{50.42,15.33},
        {50.22,16.00},{50.31,16.63},{49.97,17.75},{49.80,18.16},
        {49.49,18.54},{49.37,19.83},{49.20,20.07},{49.00,20.61},
        {49.12,21.00},{49.37,22.07},{49.27,22.56},{49.55,22.86},
        {50.14,23.27},{50.38,23.96},{50.73,24.10},{51.27,23.63},
        {51.63,24.14},{52.10,23.71},{52.75,23.90},{53.47,23.96},
        {54.04,22.89},{54.14,22.07},{54.22,21.55},{54.40,21.10},
        {54.31,20.50},{54.00,19.66},{54.19,18.97},{54.44,18.58},
        {54.83,18.33}
    };
    QPolygonF poly;
    for (const auto& p : border) poly << toScene(p.first, p.second);
    m_scene->addPolygon(poly, QPen(QColor("#5d8a5e"), 2), QBrush(QColor("#c8dfc8")));

    auto* lbl = m_scene->addText("Scroll = zoom   Drag = przesuwanie   Kliknij stację = wybierz");
    lbl->setDefaultTextColor(QColor("#888"));
    QFont f = lbl->font(); f.setPointSize(7); lbl->setFont(f);
    lbl->setPos(4, H - 18);
}

void MapWidget::showStations(const std::vector<Station>& stations) {
    for (auto* item : m_scene->items()) {
        if (dynamic_cast<StationDot*>(item)) {
            m_scene->removeItem(item);
            delete item;
        }
    }

    for (const auto& s : stations) {
        if (s.latitude < LAT_MIN || s.latitude > LAT_MAX) continue;
        if (s.longitude < LON_MIN || s.longitude > LON_MAX) continue;

        QString tip = QString("%1\n%2\nID: %3")
            .arg(QString::fromStdString(s.name))
            .arg(QString::fromStdString(s.city))
            .arg(s.id);

        auto* dot = new StationDot(s.id, tip);
        dot->setPos(toScene(s.latitude, s.longitude));
        m_scene->addItem(dot);
        connect(dot, &StationDot::clicked, this, &MapWidget::stationClicked);
    }
}

void MapWidget::onSearch() {
    QString q = m_searchEdit->text().trimmed().toLower();
    if (q.isEmpty()) return;

    StationDot* first = nullptr;
    for (auto* item : m_scene->items()) {
        auto* dot = dynamic_cast<StationDot*>(item);
        if (!dot) continue;
        bool match = dot->toolTip().toLower().contains(q);
        dot->setBrush(match ? QColor("#FF5722") : QColor("#2196F3"));
        dot->setScale(match ? 1.8 : 1.0);
        dot->setZValue(match ? 20 : 10);
        if (match && !first) first = dot;
    }
    if (first) m_view->centerOn(first);
}


bool MapWidget::eventFilter(QObject* obj, QEvent* event) {
    if (obj == m_view->viewport() && event->type() == QEvent::Wheel) {
        QWheelEvent* we = static_cast<QWheelEvent*>(event);
        double factor = we->angleDelta().y() > 0 ? 1.15 : 1.0 / 1.15;
        m_view->setTransformationAnchor(QGraphicsView::AnchorUnderMouse);
        m_view->scale(factor, factor);
        return true;
    }
    return QWidget::eventFilter(obj, event);
}
