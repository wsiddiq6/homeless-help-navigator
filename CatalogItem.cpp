#include "CatalogItem.h"
#include <sstream>

std::string CatalogItem::toRow() const {
    std::ostringstream os;
    os << sku_ << "," << name_ << "," << unitCost_ << "," << priority_;
    return os.str();
}
