#ifndef CART_H
#define CART_H

#include "Item.cpp"
#include <vector>
#include <numeric>

class Cart {

private:
    std::vector<Item> items;

public:
    void add(const Item& i);
    int getNumItems() const;
    int getItemPrice() const;
    int total() const;
    const std::vector<Item>& all() const;
};

#endif // CART_H
