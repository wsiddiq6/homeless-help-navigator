#ifndef RECEIPTWRITER_H
#define RECEIPTWRITER_H

#include "Receipt.h"
#include "Donation.h"
#include <string>

class ReceiptWriter {
public:
    Receipt save(const Donation& d, int impact);
};

#endif // RECEIPTWRITER_H
