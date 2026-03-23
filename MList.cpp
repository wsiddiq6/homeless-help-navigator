#include "MList.h"

void MList::add(const std::string& line)       { rows_.push_back(line); }
size_t MList::size() const                      { return rows_.size(); }
const std::vector<std::string>& MList::data() const { return rows_; }
std::string MList::get(size_t index) const {
    if (index < rows_.size()) return rows_[index];
    return "";
}
bool MList::empty() const                       { return rows_.empty(); }
void MList::clear()                             { rows_.clear(); }
