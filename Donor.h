#ifndef DONOR_H
#define DONOR_H

#include <string>
#include <iostream>
#include "Donation.h"
#include "DonationRepository.h"

class Donor {
private:
    std::string username_;
    DonationRepository* repo_{nullptr};

public:
    Donor(std::string u, DonationRepository* r) : username_(std::move(u)), repo_(r) {}

    void makeDonation(const Donation& d);
    void viewHistory() const;
};

#endif // DONOR_H
