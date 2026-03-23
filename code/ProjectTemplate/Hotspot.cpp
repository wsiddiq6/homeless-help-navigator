#include "Hotspot.h"
#include <sstream>

void Hotspot::addReport(Report r) {
    reports.push_back(r);
    // simple heuristic for demo
    demandScore = static_cast<int>(reports.size()) * 10
                  + static_cast<int>(needs.size())   * 2;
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

void Hotspot::setId(int v) { id = v; }
void Hotspot::setTitle(const std::string& t) { title = t; }
void Hotspot::setLatLon(double la, double lo) { latitude = la; longitude = lo; }
