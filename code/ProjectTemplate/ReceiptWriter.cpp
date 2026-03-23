#include "ReceiptWriter.h"

Receipt ReceiptWriter::save(const Donation& d, int impact) {
    std::string code = "R-" + std::to_string(d.getId()) + "-" + std::to_string(impact);
    std::string link = "file:///receipts/" + code + ".pdf";
    return Receipt(code, link);
}
