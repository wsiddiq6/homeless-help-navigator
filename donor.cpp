#include "Donor.h"

void Donor::makeDonation(const Donation& d) {
    if (repo_) repo_->add(username_, d);
}

void Donor::viewHistory() const {
    if (!repo_) return;
    auto list = repo_->getByUser(username_);
    for (const auto& row : list.data()) std::cout << row << "\n";
}
