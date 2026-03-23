#ifndef MAPVIEW_H
#define MAPVIEW_H

#include <QWidget>
#include <QGraphicsScene>
#include <QGraphicsEllipseItem>
#include <vector>
#include "Hotspot.h"

namespace Ui {
class MapView;
}

class MapView : public QWidget
{
    Q_OBJECT

public:
    explicit MapView(QWidget *parent = nullptr);
    ~MapView();
    
    bool eventFilter(QObject* obj, QEvent* event) override;

    void refreshHotspots();

private slots:
    void onReportHotspotClicked();
    void onSubmitReportClicked();
    void onCancelReportClicked();
    void onHotspotClicked(int hotspotId);
    void onViewImpactClicked();
    void onToggleLowIncomeOverlay(bool checked);
    void onHotspotListSelectionChanged();
    void onAttachMediaClicked();
    void onMapClicked(const QPointF& scenePos);
    void onToggleRouteView(bool checked);

private:
    Ui::MapView *ui;
    QGraphicsScene *mapScene_;
    bool lowIncomeOverlayVisible_{false};
    bool routesVisible_{false}; // Routes hidden by default
    std::string attachedMediaPath_;
    std::vector<int> selectedHotspotsForRoute_; // For admin route creation
    
    void setupMap();
    void drawHotspots();
    void drawLowIncomeOverlay();
    void drawRoutes();
    void updateEssentialsList(int hotspotId);
    void createRouteFromSelection();
    QPointF latLonToScenePos(double lat, double lon);
    QPointF scenePosToLatLon(const QPointF& scenePos);
    void updateMapBounds(); // Update bounds based on all hotspots
    
    // Map bounds (Toronto area - defaults, but will be updated dynamically)
    double minLat_ = 43.62;
    double maxLat_ = 43.68;
    double minLon_ = -79.42;
    double maxLon_ = -79.36;
};

#endif // MAPVIEW_H
