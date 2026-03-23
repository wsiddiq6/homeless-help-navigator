#ifndef CATALOGITEM_H
#define CATALOGITEM_H

#include <string>

class CatalogItem {
private:
    std::string sku_;
    std::string name_;
    double unitCost_{0.0};
    int priority_{0};

public:
    CatalogItem() = default;
    CatalogItem(std::string sku, std::string name, double unitCost, int priority = 0)
        : sku_(std::move(sku)), name_(std::move(name)), unitCost_(unitCost), priority_(priority) {}

    const std::string& getSku()   const { return sku_; }
    const std::string& getName()  const { return name_; }
    double             getUnitCost() const { return unitCost_; }
    int                getPriority() const { return priority_; }

    std::string toRow() const; // "sku,name,unitCost,priority"
};

#endif // CATALOGITEM_H
