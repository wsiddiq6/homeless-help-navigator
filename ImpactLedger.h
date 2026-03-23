#ifndef IMPACTLEDGER_H
#define IMPACTLEDGER_H

#include "Donation.h"
#include "NotificationService.h"
#include <vector>

class ImpactLedger {
private:
    double totalDonations_{0.0};
    int peopleFed_{0};
    std::vector<NotificationService*> observers_;

public:
    void addObserver(NotificationService* obs);
    void record(const Donation& d); // updates totals & notifies
    void aggregate();               // placeholder for future

    double getTotalDonations() const { return totalDonations_; }
    int    getPeopleFed() const      { return peopleFed_; }
};

#endif // IMPACTLEDGER_H
