#include "Admin.h"

void Admin::verifyReport(Report r) { r.close(); }

void Admin::mergeHotspot(Hotspot a, Hotspot b) {
    (void)b;
    a.setTitle(a.getTitle() + " (merged)");
}

void Admin::manageCatalog(const CatalogItem& /*item*/) { /* TODO later */ }

RoutePlan Admin::planRoute(const MList& hs) {
    RoutePlan route;
    // Create stops from hotspot list
    for (size_t i = 0; i < hs.size(); ++i) {
        std::string hotspotData = hs.get(i);
        // Parse hotspot data (format: "id,title,lat,lon")
        // For now, create a simple stop
        Stop stop;
        stop.setHotspotId(static_cast<int>(i + 1));
        stop.setOrder(static_cast<int>(i + 1));
        stop.setNote("Stop " + std::to_string(i + 1));
        route.addStops(stop);
    }
    return route;
}
