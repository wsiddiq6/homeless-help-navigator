#include "DonationService.h"

DonationService::DonationService(DonationRepository* r, ImpactLedger* l,
                std::unique_ptr<IPaymentProcessor> p)
    : repo(r), ledger(l), processor(std::move(p)) 
{
    if (!processor) {
        processor = std::make_unique<MockProcessor>();
    }
}

bool DonationService::process(const std::string& username, const Donation& d) {
    if (d.getKind() == DonationKind::Monetary) {
        if (!processor->charge(d.getAmount())) return false;
    }
    if (repo)   repo->add(username, d);
    if (ledger) ledger->record(d);
    // Note: Donations are saved via DataManager::saveAll() on shutdown
    // For immediate persistence, DataManager should call saveDonations() after processing
    return true;
}
