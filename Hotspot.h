#ifndef HOTSPOT_H
#define HOTSPOT_H

#include <string>
#include <vector>
#include "Report.h"
#include "MList.h"
#include "CatalogItem.h"

class Hotspot
{
private:
    int id{0};
    std::string title;
    double latitude{0.0};
    double longitude{0.0};
    int demandScore{0};
    bool verified{false};
    std::vector<Report>     reports;
    std::vector<CatalogItem> needs;

public:
    void addReport(Report r);

    MList currentNeeds() const;

    void addNeed(const CatalogItem& item);

    int getId() const;
    std::string getTitle() const;
    double getLatitude() const;
    double getLongitude() const;
    int getDemandScore() const;
    bool isVerified() const;

    void setId(int v);
    void setTitle(const std::string& t);
    void setLatLon(double la,double lo);
    void setVerified(bool v);
};

#endif // HOTSPOT_H
