#include "Cart.h"

void Cart::add(const Item& i) { 
    items.push_back(i); 
}

int Cart::getNumItems() const { 
    return static_cast<int>(items.size()); 
}

int Cart::getItemPrice() const { 
    return items.empty() ? 0 : items.back().getPrice(); 
}

int Cart::total() const {
    int sum = 0;
    for (const auto& it : items) 
        sum += it.getPrice();
    return sum;
}

const std::vector<Item>& Cart::all() const { 
    return items; 
}
