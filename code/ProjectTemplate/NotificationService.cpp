#include "NotificationService.h"

void NotificationService::notifyImpactChanged(double totalDonations, int peopleFed) {
    std::cout << "[Notify] Impact changed: $" << totalDonations
              << " total, people fed: " << peopleFed << std::endl;
}
