#ifndef DATAMANAGER_H
#define DATAMANAGER_H

#include <string>
#include <vector>
#include <memory>
#include "SignUp.h"
#include "Hotspot.h"
#include "CatalogItem.h"
#include "RoutePlan.h"
#include "DonationRepository.h"
#include "ImpactLedger.h"
#include "NotificationService.h"
#include "DonationService.h"

/**
 * Centralized data management layer.
 * Handles loading/saving persistent data and provides access to business logic services.
 */
class DataManager {
public:
    static DataManager& instance();

    // Initialization
    void initialize();
    void shutdown();

    // User management
    SignUp& getSignUp();
    bool authenticateUser(const std::string& username, const std::string& password, std::string& role);

    // Hotspot management
    std::vector<Hotspot>& getHotspots();
    void addHotspot(const Hotspot& h);
    void saveHotspots();
    void loadHotspots();

    // Catalog management
    std::vector<CatalogItem>& getCatalog();
    void addCatalogItem(const CatalogItem& item);
    void saveCatalog();
    void loadCatalog();
    
    // Route management
    std::vector<RoutePlan>& getRoutes();
    void addRoute(const RoutePlan& route);

    // Donation services
    DonationRepository& getDonationRepository();
    ImpactLedger& getImpactLedger();
    DonationService& getDonationService();
    void saveDonationsNow(); // Force immediate save of donations

    // Data persistence
    void saveAll();
    void loadAll();
    void saveUsers(); // Public so login window can save new users
    void saveDonations();
    void loadDonations();
    void saveRoutes();
    void loadRoutes();
    void saveImpactLedger();
    void loadImpactLedger();
    void resetToDefaults(); // Reset all data to default values (admin only)

private:
    DataManager();
    ~DataManager() = default;
    DataManager(const DataManager&) = delete;
    DataManager& operator=(const DataManager&) = delete;

    // User data
    SignUp signup_;
    void loadUsers();

    // Hotspot data
    std::vector<Hotspot> hotspots_;

    // Catalog data
    std::vector<CatalogItem> catalog_;
    
    // Route data
    std::vector<RoutePlan> routes_;

    // Donation services
    DonationRepository donationRepo_;
    ImpactLedger impactLedger_;
    NotificationService notificationService_;
    std::unique_ptr<DonationService> donationService_;

    // Data directory
    std::string dataDir_;
};

#endif // DATAMANAGER_H
