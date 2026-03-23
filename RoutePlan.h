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
    std::string volunteerName_; // Name of assigned volunteer (empty if unassigned)
    std::vector<Stop> stops_;

public:
    RoutePlan();
    RoutePlan(int id, const std::string& createdAt);
    void addStops(const Stop& s);
    int  totalStops() const { return static_cast<int>(stops_.size()); }
    const std::vector<Stop>& getStops() const { return stops_; }

    int                 getId() const { return id_; }
    const std::string&  getCreatedAt() const { return createdAt_; }
    const std::string&  getStatus() const { return status_; }
    void setStatus(const std::string& status) { status_ = status; }
    const std::string& getVolunteer() const { return volunteerName_; }
    void setVolunteer(const std::string& volunteerName) { volunteerName_ = volunteerName; }
    bool isAssigned() const { return !volunteerName_.empty(); }
};

#endif // ROUTEPLAN_H
