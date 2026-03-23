#ifndef ADMIN_H
#define ADMIN_H

#include "Report.h"
#include "Hotspot.h"
#include "CatalogItem.h"
#include "RoutePlan.h"
#include "MList.h"

class Admin {
public:
    void verifyReport(Report r);
    void mergeHotspot(Hotspot a, Hotspot b);
    void manageCatalog(const CatalogItem&);
    RoutePlan planRoute(const MList&);
};

#endif // ADMIN_H
