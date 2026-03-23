#ifndef RECEIPT_H
#define RECEIPT_H

#include <string>

class Receipt {
private:
    std::string code_;
    std::string pdfLink_;

public:
    Receipt() = default;
    Receipt(std::string c, std::string link) : code_(std::move(c)), pdfLink_(std::move(link)) {}

    const std::string& getCode()   const { return code_; }
    const std::string& getPdfLink()const { return pdfLink_; }
};

#endif // RECEIPT_H
