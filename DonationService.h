#ifndef DONATIONSERVICE_H
#define DONATIONSERVICE_H

#include <memory>
#include <string>
#include "Donation.h"
#include "DonationRepository.h"
#include "ImpactLedger.h"

// Strategy
struct IPaymentProcessor {
    virtual ~IPaymentProcessor() = default;
    virtual bool charge(double amount) = 0;
};

class MockProcessor : public IPaymentProcessor {
public:
    bool charge(double amount) override { (void)amount; return true; }
};

class CreditCardProcessor : public IPaymentProcessor {
public:
    bool charge(double amount) override { return amount >= 0.0; }
};

class DonationService
{
private:
    DonationRepository* repo{nullptr};
    ImpactLedger* ledger{nullptr};
    std::unique_ptr<IPaymentProcessor> processor;

public:
    DonationService(DonationRepository* r, ImpactLedger* l,
                    std::unique_ptr<IPaymentProcessor> p = std::make_unique<MockProcessor>());

    bool process(const std::string& username, const Donation& d);
};

#endif // DONATIONSERVICE_H
