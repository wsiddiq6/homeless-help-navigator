#include "Hotspot.h"
#include <sstream>

void Hotspot::addReport(Report r) {
    reports.push_back(r);
    // Calculate demand score based on reports and needs
    // Base score from number of reports (each report = 10 points)
    // Plus needs priority (each need's priority contributes)
    int reportsScore = static_cast<int>(reports.size()) * 10;
    int needsScore = 0;
    for (const auto& need : needs) {
        needsScore += need.getPriority();
    }
    demandScore = reportsScore + needsScore;
    
    // Ensure minimum score if hotspot exists
    if (demandScore == 0 && (reports.size() > 0 || needs.size() > 0)) {
        demandScore = 5; // Minimum baseline
    }
}

MList Hotspot::currentNeeds() const {
    MList list;
    for (const auto& n : needs) {
        list.add(n.getSku() + "," + n.getName());
    }
    return list;
}

void Hotspot::addNeed(const CatalogItem& item) { needs.push_back(item); }

int         Hotspot::getId()        const { return id; }
std::string Hotspot::getTitle()     const { return title; }
double      Hotspot::getLatitude()  const { return latitude; }
double      Hotspot::getLongitude() const { return longitude; }
int         Hotspot::getDemandScore() const { return demandScore; }
bool        Hotspot::isVerified() const { return verified; }

void Hotspot::setId(int v) { id = v; }
void Hotspot::setTitle(const std::string& t) { title = t; }
void Hotspot::setLatLon(double la, double lo) { latitude = la; longitude = lo; }
void Hotspot::setVerified(bool v) { verified = v; }
