#include <iostream>

#include "Cart.cpp"
#include "Donation.h"
#include "DonationRepository.h"
#include "ImpactLedger.h"
#include "NotificationService.h"
#include "ImportExportService.h"
#include "ReceiptWriter.h"
#include "DonationService.cpp"

int main() {
    DonationRepository repo;
    ImpactLedger       ledger;
    NotificationService notifier;
    ledger.addObserver(&notifier);

    // Service (use default MockProcessor strategy from DonationService.cpp)
    DonationService svc(&repo, &ledger);

    // ---- Demo 1: make a simple donation ----
    Donation d;

    if (svc.process("alice", d)) {
        ReceiptWriter rw;
        auto receipt = rw.save(d, d.computeImpact());
        std::cout << "OK: code=" << receipt.getCode()
                  << "  pdf=" << receipt.getPdfLink() << "\n";
    } else {
        std::cout << "Payment failed.\n";
    }

    // ---- Demo 2: show Cart working ----
    Cart c;
    Item i;
    c.add(i);
    std::cout << "Cart items: " << c.getNumItems()
              << ", last item price: " << c.getItemPrice() << "\n";

    // ---- Export an impact CSV line ----
    ImportExportService io;
    std::cout << io.exportImpactCsv(ledger.getTotalDonations(),
                                    ledger.getPeopleFed());

    return 0;
}
