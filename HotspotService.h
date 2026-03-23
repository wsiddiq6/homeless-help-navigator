#ifndef HOTSPOTSERVICE_H
#define HOTSPOTSERVICE_H

#include "MList.h"
#include "Report.h"

class HotspotService {
public:
    MList hotspots();       // list of rows "id,title,lat,lon,score=.."
    void verify(Report& r);
};

#endif // HOTSPOTSERVICE_H
