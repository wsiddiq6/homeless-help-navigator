#include "ImpactLedger.h"

void ImpactLedger::addObserver(NotificationService* obs) {
    if (obs) observers_.push_back(obs);
}

void ImpactLedger::record(const Donation& d) {
    totalDonations_ += d.totalValue();
    peopleFed_      += d.computeImpact();
    for (auto* o : observers_) o->notifyImpactChanged(totalDonations_, peopleFed_);
}

void ImpactLedger::aggregate() { /* no-op for now */ }
