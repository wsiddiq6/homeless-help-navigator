#include "DonationRepository.h"

void DonationRepository::add(const std::string& username, const Donation& d) {
    byUser_[username].push_back(d);
    allDonations_.push_back(d);
}

MList DonationRepository::getByUser(const std::string& username) const {
    MList out;
    auto it = byUser_.find(username);
    if (it == byUser_.end()) return out;
    for (const auto& d : it->second) {
        out.add("Donation#" + std::to_string(d.getId()) +
                ",$" + std::to_string(d.totalValue()) +
                ",impact=" + std::to_string(d.computeImpact()));
    }
    return out;
}

std::vector<Donation> DonationRepository::getDonationsByUser(const std::string& username) const {
    auto it = byUser_.find(username);
    if (it == byUser_.end()) return std::vector<Donation>();
    return it->second;
}

void DonationRepository::update(int id, const Donation& d) {
    for (auto& kv : byUser_) {
        for (auto& existing : kv.second) {
            if (existing.getId() == id) { existing = d; return; }
        }
    }
}

MList DonationRepository::getEntries() const {
    MList out;
    for (const auto& kv : byUser_) {
        out.add(kv.first + ":" + std::to_string(kv.second.size()) + " donations");
    }
    return out;
}

std::string DonationRepository::getDonorUsername(int donationId) const {
    for (const auto& kv : byUser_) {
        for (const auto& donation : kv.second) {
            if (donation.getId() == donationId) {
                return kv.first;
            }
        }
    }
    return "Unknown";
}
