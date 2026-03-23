#include "Admin.h"

void Admin::verifyReport(Report r) { r.close(); }

void Admin::mergeHotspot(Hotspot a, Hotspot b) {
    (void)b;
    a.setTitle(a.getTitle() + " (merged)");
}

void Admin::manageCatalog(const CatalogItem& /*item*/) { /* TODO later */ }

RoutePlan Admin::planRoute(const MList& /*hs*/) { return RoutePlan(); }
