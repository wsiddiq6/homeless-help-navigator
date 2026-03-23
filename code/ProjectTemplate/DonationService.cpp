#include "Donation.h"
#include "DonationRepository.h"
#include "ImpactLedger.h"
#include <memory>

// ---- Strategy interface ----
struct IPaymentProcessor {
    virtual ~IPaymentProcessor() = default;
    virtual bool charge(double amount) = 0;
};

// Concrete strategies
class MockProcessor : public IPaymentProcessor {
public:
    bool charge(double amount) override { (void)amount; return true; }
};

class CreditCardProcessor : public IPaymentProcessor {
public:
    bool charge(double amount) override { return amount >= 0.0; }
};

// simple factory helper for main/demo
inline std::unique_ptr<IPaymentProcessor> makeCreditCardProcessor() {
    return std::make_unique<CreditCardProcessor>();
}

// ---- Service ----
class DonationService {
private:
    DonationRepository* repo_{nullptr};
    ImpactLedger* ledger_{nullptr};
    std::unique_ptr<IPaymentProcessor> processor_;

public:
    DonationService(DonationRepository* r, ImpactLedger* l,
                    std::unique_ptr<IPaymentProcessor> p = std::make_unique<MockProcessor>())
        : repo_(r), ledger_(l), processor_(std::move(p)) {}

    bool process(const std::string& username, const Donation& d) {
        if (d.getKind() == DonationKind::Monetary) {
            if (!processor_->charge(d.getAmount())) return false;
        }
        if (repo_)   repo_->add(username, d);
        if (ledger_) ledger_->record(d);
        return true;
    }
};
