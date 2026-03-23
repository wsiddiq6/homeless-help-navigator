#ifndef ITEM_H
#define ITEM_H

#include <string>

class Item {
private:
    std::string name{"Generic Item"};
    int price{5};

public:
    Item() = default;
    Item(std::string n, int p) : name(std::move(n)), price(p) {}

    int getPrice() const { return price; }
    const std::string& getName() const { return name; }
    void setPrice(int p) { price = p; }
    void setName(const std::string& n) { name = n; }
};

#endif // ITEM_H
