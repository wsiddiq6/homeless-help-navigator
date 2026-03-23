#ifndef ROUTEPLAN_H
#define ROUTEPLAN_H

#include <string>
#include <vector>
#include "Stop.h"

class RoutePlan {
private:
    int id_{0};
    std::string createdAt_;
    std::string status_{"new"};
    std::vector<Stop> stops_;

public:
    void addStops(const Stop& s);
    int  totalStops() const { return static_cast<int>(stops_.size()); }

    int                 getId() const { return id_; }
    const std::string&  getCreatedAt() const { return createdAt_; }
    const std::string&  getStatus() const { return status_; }
};

#endif // ROUTEPLAN_H
