#ifndef DONATIONREPOSITORY_H
#define DONATIONREPOSITORY_H

#include "MList.h"
#include "Donation.h"
#include <string>
#include <unordered_map>
#include <vector>

class DonationRepository {
private:
    std::unordered_map<std::string, std::vector<Donation>> byUser_;
    std::vector<Donation> allDonations_;

public:
    void add(const std::string& username, const Donation& d);
    MList getByUser(const std::string& username) const;
    std::vector<Donation> getDonationsByUser(const std::string& username) const;
    void update(int id, const Donation& d);
    MList getEntries() const;
    const std::vector<Donation>& getAll() const { return allDonations_; }
    std::string getDonorUsername(int donationId) const;
};

#endif // DONATIONREPOSITORY_H
