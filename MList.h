#ifndef MLIST_H
#define MLIST_H

#include <vector>
#include <string>

class MList{
private:
    std::vector<std::string> rows_;

public:
    void add(const std::string& line);
    size_t size() const;
    const std::vector<std::string>& data() const;
    std::string get(size_t index) const;
    bool empty() const;
    void clear();
};

#endif // MLIST_H
