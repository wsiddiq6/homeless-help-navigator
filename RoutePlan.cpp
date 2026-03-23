#include "RoutePlan.h"
#include <ctime>
#include <sstream>
#include <iomanip>

RoutePlan::RoutePlan() {
    id_ = 0;
    time_t now = time(0);
    struct tm tstruct;
    char buf[80];
    localtime_s(&tstruct, &now);
    strftime(buf, sizeof(buf), "%Y-%m-%d %X", &tstruct);
    createdAt_ = std::string(buf);
}

RoutePlan::RoutePlan(int id, const std::string& createdAt) {
    id_ = id;
    createdAt_ = createdAt;
}

void RoutePlan::addStops(const Stop& s) { stops_.push_back(s); }
