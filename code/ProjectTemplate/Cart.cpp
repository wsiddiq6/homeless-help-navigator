#include "Item.cpp"
#include <vector>

class Cart {
private:
    std::vector<Item> items;

public:
    void add(const Item& i) { items.push_back(i); }
    int  getNumItems() const { return static_cast<int>(items.size()); }
    int  getItemPrice() const { return items.empty() ? 0 : items.back().getPrice(); }
    int  total() const {
        int sum = 0;
        for (const auto& it : items) sum += it.getPrice();
        return sum;
    }
    const std::vector<Item>& all() const { return items; }
};
