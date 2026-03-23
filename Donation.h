#ifndef DONATION_H
#define DONATION_H

#include <string>
#include <utility>
#include <vector>
#include <chrono>
#include <ctime>
#include <cstdio>

#include "DonationKind.h"
#include "CatalogItem.h"

class Donation {
public:
    // ---- Builder forward declaration ----
    class Builder;

    Donation() = default;

    // Domain ops
    void addLine(const CatalogItem& item, int qty) { lines_.push_back({item, qty}); }

    double totalValue() const {
        if (kind_ == DonationKind::Monetary) return amount_;
        double sum = 0.0;
        for (const auto& p : lines_) {
            sum += p.first.getUnitCost() * static_cast<double>(p.second);
        }
        return sum;
    }

    int computeImpact() const {
        // simple demo rule: each $5 feeds 1 person
        return static_cast<int>(totalValue() / 5.0);
    }

    // Getters
    int getId() const { return id_; }
    DonationKind getKind() const { return kind_; }
    double getAmount() const { return amount_; }
    const std::string& getDate() const { return date_; }

private:
    int id_{0};
    DonationKind kind_{DonationKind::Monetary};
    double amount_{0.0};             // used for Monetary
    std::string date_;               // ISO-ish string "YYYY-MM-DD"
    std::vector<std::pair<CatalogItem,int>> lines_; // used for InKind

    // Allow Builder to mutate internals
    friend class Builder;
};

class Donation::Builder {
    Donation d_;
public:
    Builder& withId(int id) { d_.id_ = id; return *this; }

    // Monetary donation
    Builder& monetary(double dollars) {
        d_.kind_ = DonationKind::Monetary;
        d_.amount_ = dollars;
        return *this;
    }

    Builder& inKind() {
        d_.kind_ = DonationKind::InKind;
        return *this;
    }

    // In-kind donations
    Builder& addLine(const CatalogItem& item, int qty) {
        d_.lines_.push_back({item, qty});
        return *this;
    }

    // Placeholder date like "2025-10-09"
    Builder& today() {
        // Get current date
        auto now = std::chrono::system_clock::now();
        auto time_t = std::chrono::system_clock::to_time_t(now);
        std::tm tm_buf;
#ifdef _WIN32
        localtime_s(&tm_buf, &time_t);
#else
        localtime_r(&time_t, &tm_buf);
#endif
        char dateStr[11];
        std::snprintf(dateStr, sizeof(dateStr), "%04d-%02d-%02d",
                     tm_buf.tm_year + 1900, tm_buf.tm_mon + 1, tm_buf.tm_mday);
        d_.date_ = dateStr;
        return *this;
    }
    
    Builder& withDate(const std::string& date) {
        d_.date_ = date;
        return *this;
    }

    Donation build() { return d_; }
};

#endif // DONATION_H
