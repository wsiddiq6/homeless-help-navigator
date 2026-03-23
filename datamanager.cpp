#include "datamanager.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <QDir>
#include <QStandardPaths>
#include <QString>
#include <QStringList>
#include "DonationKind.h"
#include "Report.h"

DataManager::DataManager() {
    // Set data directory to application data location
    QString appData = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir dir(appData);
    if (!dir.exists()) {
        dir.mkpath(".");
    }
    dataDir_ = appData.toStdString() + "/";
}

DataManager& DataManager::instance() {
    static DataManager instance;
    return instance;
}

void DataManager::initialize() {
    // Set up observer pattern
    impactLedger_.addObserver(&notificationService_);
    
    // Create donation service
    donationService_ = std::make_unique<DonationService>(&donationRepo_, &impactLedger_);
    
    // Load all data
    loadAll();
    
    std::cout << "DataManager initialized. Data directory: " << dataDir_ << std::endl;
}

void DataManager::shutdown() {
    saveAll();
}

SignUp& DataManager::getSignUp() {
    return signup_;
}

bool DataManager::authenticateUser(const std::string& username, const std::string& password, std::string& role) {
    // Load users first to ensure SignUp has the latest data
    loadUsers();
    
    // Use SignUp's authenticate method
    return signup_.authenticate(username, password, role);
}

std::vector<Hotspot>& DataManager::getHotspots() {
    return hotspots_;
}

void DataManager::addHotspot(const Hotspot& h) {
    hotspots_.push_back(h);
    saveHotspots();
}

std::vector<CatalogItem>& DataManager::getCatalog() {
    return catalog_;
}

std::vector<RoutePlan>& DataManager::getRoutes() {
    return routes_;
}

void DataManager::addRoute(const RoutePlan& route) {
    routes_.push_back(route);
    saveRoutes();
}

void DataManager::addCatalogItem(const CatalogItem& item) {
    catalog_.push_back(item);
    saveCatalog();
}

DonationRepository& DataManager::getDonationRepository() {
    return donationRepo_;
}

ImpactLedger& DataManager::getImpactLedger() {
    return impactLedger_;
}

DonationService& DataManager::getDonationService() {
    return *donationService_;
}

void DataManager::saveDonationsNow() {
    saveDonations();
}

void DataManager::loadAll() {
    loadUsers();
    loadHotspots();
    loadCatalog();
    loadDonations();
    loadRoutes();
    loadImpactLedger();
}

void DataManager::saveAll() {
    saveUsers();
    saveHotspots();
    saveCatalog();
    saveDonations();
    saveRoutes();
    saveImpactLedger();
}

void DataManager::loadUsers() {
    std::string filepath = dataDir_ + "users.csv";
    std::ifstream file(filepath);
    
    // Always ensure default admin account exists
    bool adminExists = false;
    
    if (file.is_open()) {
        std::string line;
        // Skip header
        std::getline(file, line);
        
        while (std::getline(file, line)) {
            std::stringstream ss(line);
            std::string username, password, role;
            
            std::getline(ss, username, ',');
            std::getline(ss, password, ',');
            std::getline(ss, role, ',');
            
            if (username == "admin") {
                adminExists = true;
            }
            
            if (!username.empty()) {
                signup_.signupRegister(username, password, role);
            }
        }
        file.close();
    }
    
    // Create default admin account if it doesn't exist
    if (!adminExists) {
        std::cout << "Creating default admin account (username: admin, password: admin123)" << std::endl;
        signup_.signupRegister("admin", "admin123", "admin");
        saveUsers();
    }
    
    std::string line;
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string username, password, role;
        
        std::getline(ss, username, ',');
        std::getline(ss, password, ',');
        std::getline(ss, role, ',');
        
        if (!username.empty()) {
            signup_.signupRegister(username, password, role);
        }
    }
    
    file.close();
}

void DataManager::saveUsers() {
    std::string filepath = dataDir_ + "users.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save users to " << filepath << std::endl;
        return;
    }
    
    file << "username,password,role\n";
    
    // Save all users from SignUp
    const auto& users = signup_.getUsers();
    for (const auto& [username, passRole] : users) {
        file << username << "," << passRole.first << "," << passRole.second << "\n";
    }
    
    file.close();
}

void DataManager::loadHotspots() {
    std::string filepath = dataDir_ + "hotspots.csv";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cout << "No hotspots file found, creating sample data" << std::endl;
        // Create sample hotspots (all verified by default) - spread out across the city
        Hotspot h1;
        h1.setId(1);
        h1.setTitle("Downtown Shelter Area");
        h1.setLatLon(43.6500, -79.3800); // Downtown Toronto (center)
        h1.setVerified(true); // Default verified
        // Add default needs
        h1.addNeed(CatalogItem("FOOD001", "Canned Soup", 2.50, 10));
        h1.addNeed(CatalogItem("CLOTH001", "Winter Jacket", 50.00, 10));
        h1.addNeed(CatalogItem("HYGIENE001", "Soap Bar", 1.50, 7));
        // Add a sample report to generate demand score
        Report r1;
        h1.addReport(r1);
        hotspots_.push_back(h1);
        
        Hotspot h2;
        h2.setId(2);
        h2.setTitle("Community Center");
        h2.setLatLon(43.7500, -79.4500); // North-West (significantly spread out)
        h2.setVerified(true); // Default verified
        h2.addNeed(CatalogItem("FOOD002", "Bread Loaf", 3.00, 9));
        h2.addNeed(CatalogItem("CLOTH002", "Blanket", 25.00, 9));
        h2.addNeed(CatalogItem("HYGIENE002", "Toothbrush", 2.00, 7));
        Report r2;
        h2.addReport(r2);
        hotspots_.push_back(h2);
        
        Hotspot h3;
        h3.setId(3);
        h3.setTitle("Food Bank Location");
        h3.setLatLon(43.5800, -79.2800); // South-East (significantly spread out)
        h3.setVerified(true); // Default verified
        h3.addNeed(CatalogItem("FOOD003", "Rice Bag (5kg)", 15.00, 8));
        h3.addNeed(CatalogItem("HYGIENE003", "Shampoo", 4.00, 6));
        Report r3;
        h3.addReport(r3);
        hotspots_.push_back(h3);
        
        saveHotspots();
        return;
    }
    
    std::string line;
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, title, latStr, lonStr, verifiedStr;
        
        std::getline(ss, idStr, ',');
        std::getline(ss, title, ',');
        std::getline(ss, latStr, ',');
        std::getline(ss, lonStr, ',');
        std::getline(ss, verifiedStr, ','); // May be empty for old files
        
        if (!idStr.empty()) {
            Hotspot h;
            h.setId(std::stoi(idStr));
            h.setTitle(title);
            h.setLatLon(std::stod(latStr), std::stod(lonStr));
            // Set verified status (default to true for old files without this field, or if verifiedStr is "1")
            if (verifiedStr.empty() || verifiedStr == "1") {
                h.setVerified(true); // Default verified for existing hotspots
            } else {
                h.setVerified(verifiedStr == "1");
            }
            hotspots_.push_back(h);
        }
    }
    
    file.close();
}

void DataManager::saveHotspots() {
    std::string filepath = dataDir_ + "hotspots.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save hotspots to " << filepath << std::endl;
        return;
    }
    
    file << "id,title,latitude,longitude,verified\n";
    for (const auto& h : hotspots_) {
        file << h.getId() << ","
             << h.getTitle() << ","
             << h.getLatitude() << ","
             << h.getLongitude() << ","
             << (h.isVerified() ? "1" : "0") << "\n";
    }
    
    file.close();
}

void DataManager::loadCatalog() {
    std::string filepath = dataDir_ + "catalog.csv";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cout << "No catalog file found, creating sample items" << std::endl;
        // Create sample catalog items
        catalog_.push_back(CatalogItem("FOOD001", "Canned Soup", 2.50, 10));
        catalog_.push_back(CatalogItem("FOOD002", "Bread Loaf", 3.00, 9));
        catalog_.push_back(CatalogItem("FOOD003", "Rice Bag (5kg)", 15.00, 8));
        catalog_.push_back(CatalogItem("CLOTH001", "Winter Jacket", 50.00, 10));
        catalog_.push_back(CatalogItem("CLOTH002", "Blanket", 25.00, 9));
        catalog_.push_back(CatalogItem("HYGIENE001", "Soap Bar", 1.50, 7));
        catalog_.push_back(CatalogItem("HYGIENE002", "Toothbrush", 2.00, 7));
        catalog_.push_back(CatalogItem("HYGIENE003", "Shampoo", 4.00, 6));
        
        saveCatalog();
        return;
    }
    
    std::string line;
    // Skip header
    std::getline(file, line);
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string sku, name, costStr, priorityStr;
        
        std::getline(ss, sku, ',');
        std::getline(ss, name, ',');
        std::getline(ss, costStr, ',');
        std::getline(ss, priorityStr, ',');
        
        if (!sku.empty()) {
            catalog_.push_back(CatalogItem(sku, name, std::stod(costStr), std::stoi(priorityStr)));
        }
    }
    
    file.close();
}

void DataManager::saveCatalog() {
    std::string filepath = dataDir_ + "catalog.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save catalog to " << filepath << std::endl;
        return;
    }
    
    file << "sku,name,unitCost,priority\n";
    for (const auto& item : catalog_) {
        file << item.toRow() << "\n";
    }
    
    file.close();
}
void DataManager::saveDonations() {
    std::string filepath = dataDir_ + "donations.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save donations to " << filepath << std::endl;
        return;
    }
    
    file << "id,username,kind,amount,date\n";
    const auto& allDonations = donationRepo_.getAll();
    
    for (const auto& donation : allDonations) {
        std::string username = donationRepo_.getDonorUsername(donation.getId());
        file << donation.getId() << ","
             << username << ","
             << (donation.getKind() == DonationKind::Monetary ? "monetary" : "inkind") << ","
             << donation.getAmount() << ","
             << donation.getDate() << "\n";
    }
    
    file.close();
}

void DataManager::loadDonations() {
    std::string filepath = dataDir_ + "donations.csv";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cout << "No donations file found, starting with empty donations" << std::endl;
        return;
    }
    
    std::string line;
    std::getline(file, line); // Skip header
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, username, kindStr, amountStr, date;
        
        std::getline(ss, idStr, ',');
        std::getline(ss, username, ',');
        std::getline(ss, kindStr, ',');
        std::getline(ss, amountStr, ',');
        std::getline(ss, date, ',');
        
        if (!idStr.empty() && !username.empty() && !date.empty()) {
            Donation::Builder builder;
            builder.withId(std::stoi(idStr));
            builder.withDate(date);
            
            if (kindStr == "monetary") {
                builder.monetary(std::stod(amountStr));
            } else {
                builder.inKind();
            }
            
            Donation donation = builder.build();
            donationRepo_.add(username, donation);
            impactLedger_.record(donation);
        }
    }
    
    file.close();
}

void DataManager::saveRoutes() {
    std::string filepath = dataDir_ + "routes.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save routes to " << filepath << std::endl;
        return;
    }
    
    file << "id,createdAt,status,volunteer,stops\n";
    for (const auto& route : routes_) {
        file << route.getId() << ","
             << route.getCreatedAt() << ","
             << route.getStatus() << ","
             << route.getVolunteer() << ","; // Save volunteer name
        
        QStringList stopPairs;
        for (const auto& stop : route.getStops()) {
            stopPairs.append(QString("%1:%2").arg(stop.getHotspotId()).arg(stop.getOrder()));
        }
        file << stopPairs.join(";").toStdString() << "\n";
    }
    
    file.close();
}

void DataManager::loadRoutes() {
    std::string filepath = dataDir_ + "routes.csv";
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cout << "No routes file found, starting with empty routes" << std::endl;
        return;
    }
    
    std::string line;
    std::getline(file, line); // Skip header
    
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string idStr, createdAt, status, volunteerName, stopsStr;
        
        std::getline(ss, idStr, ',');
        std::getline(ss, createdAt, ',');
        std::getline(ss, status, ',');
        std::getline(ss, volunteerName, ','); // Load volunteer name
        std::getline(ss, stopsStr, ',');
        
        if (!idStr.empty()) {
            RoutePlan route(std::stoi(idStr), createdAt);
            route.setStatus(status);
            route.setVolunteer(volunteerName); // Set volunteer name
            
            if (!stopsStr.empty()) {
                QString stopsQStr = QString::fromStdString(stopsStr);
                QStringList stopPairs = stopsQStr.split(';');
                for (const QString& pair : stopPairs) {
                    QStringList parts = pair.split(':');
                    if (parts.size() == 2) {
                        Stop stop;
                        stop.setHotspotId(parts[0].toInt());
                        stop.setOrder(parts[1].toInt());
                        route.addStops(stop);
                    }
                }
            }
            
            routes_.push_back(route);
        }
    }
    
    file.close();
}

void DataManager::saveImpactLedger() {
    std::string filepath = dataDir_ + "impact.csv";
    std::ofstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Failed to save impact ledger to " << filepath << std::endl;
        return;
    }
    
    file << "totalDonations,peopleFed\n";
    file << impactLedger_.getTotalDonations() << ","
         << impactLedger_.getPeopleFed() << "\n";
    
    file.close();
}

void DataManager::loadImpactLedger() {
    const auto& allDonations = donationRepo_.getAll();
    for (const auto& donation : allDonations) {
        impactLedger_.record(donation);
    }
}

void DataManager::resetToDefaults() {
    hotspots_.clear();
    catalog_.clear();
    routes_.clear();
    donationRepo_ = DonationRepository();
    impactLedger_ = ImpactLedger();
    
    Hotspot h1;
    h1.setId(1);
    h1.setTitle("Downtown Shelter Area");
    h1.setLatLon(43.412134, -78.488209); // Downtown Toronto (center)
    h1.setVerified(true);
    h1.addNeed(CatalogItem("FOOD001", "Canned Soup", 2.50, 10));
    h1.addNeed(CatalogItem("CLOTH001", "Winter Jacket", 50.00, 10));
    h1.addNeed(CatalogItem("HYGIENE001", "Soap Bar", 1.50, 7));
    Report r1;
    h1.addReport(r1);
    hotspots_.push_back(h1);
    
    Hotspot h2;
    h2.setId(2);
    h2.setTitle("Community Center");
    h2.setLatLon(43.413271, -79.060302); // North-West (significantly spread out)
    h2.setVerified(true);
    h2.addNeed(CatalogItem("FOOD002", "Bread Loaf", 3.00, 9));
    h2.addNeed(CatalogItem("CLOTH002", "Blanket", 25.00, 9));
    h2.addNeed(CatalogItem("HYGIENE002", "Toothbrush", 2.00, 7));
    Report r2;
    h2.addReport(r2);
    hotspots_.push_back(h2);
    
    Hotspot h3;
    h3.setId(3);
    h3.setTitle("Food Bank Location");
    h3.setLatLon(43.653051, -77.910366); // South-East (significantly spread out)
    h3.setVerified(true);
    h3.addNeed(CatalogItem("FOOD003", "Rice Bag (5kg)", 15.00, 8));
    h3.addNeed(CatalogItem("HYGIENE003", "Shampoo", 4.00, 6));
    Report r3;
    h3.addReport(r3);
    hotspots_.push_back(h3);
    
    catalog_.clear();
    catalog_.push_back(CatalogItem("FOOD001", "Canned Soup", 2.50, 10));
    catalog_.push_back(CatalogItem("FOOD002", "Bread Loaf", 3.00, 9));
    catalog_.push_back(CatalogItem("FOOD003", "Rice Bag (5kg)", 15.00, 8));
    catalog_.push_back(CatalogItem("CLOTH001", "Winter Jacket", 50.00, 10));
    catalog_.push_back(CatalogItem("CLOTH002", "Blanket", 25.00, 9));
    catalog_.push_back(CatalogItem("HYGIENE001", "Soap Bar", 1.50, 7));
    catalog_.push_back(CatalogItem("HYGIENE002", "Toothbrush", 2.00, 7));
    catalog_.push_back(CatalogItem("HYGIENE003", "Shampoo", 4.00, 6));
    
    saveAll();
    std::cout << "Data reset to defaults" << std::endl;
}

