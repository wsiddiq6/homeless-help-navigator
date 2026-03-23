#include "HotspotService.h"

MList HotspotService::hotspots() {
    MList out;
    out.add("1,Main St & 3rd,43.0,-79.0,score=42");
    out.add("2,Union Square,43.65,-79.38,score=36");
    return out;
}
void HotspotService::verify(Report& r) { r.close(); }
