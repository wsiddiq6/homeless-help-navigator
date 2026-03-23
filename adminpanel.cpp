#include "adminpanel.h"
#include "ui_adminpanel.h"
#include "datamanager.h"
#include "RoutePlan.h"
#include "Stop.h"
#include "ImportExportService.h"
#include "DonationKind.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QTableWidgetItem>
#include <QSet>
#include <QFileDialog>
#include <QFile>
#include <QTextStream>
#include <QIODevice>
#include <map>

AdminPanel::AdminPanel(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::AdminPanel)
{
    ui->setupUi(this);
    
    // Apply styling with excellent contrast and readability
    setStyleSheet(
        "QWidget { "
        "    background-color: #ffffff; "
        "    color: #212529; "
        "}"
        "QLabel { "
        "    color: #212529; "
        "    font-weight: 600; "
        "    font-size: 12pt; "
        "    background-color: transparent; "
        "}"
        "QTabWidget::pane { "
        "    border: 1px solid #dee2e6; "
        "    background-color: #ffffff; "
        "    top: -1px; "
        "}"
        "QTabBar::tab { "
        "    background-color: #e9ecef; "
        "    color: #212529; "
        "    padding: 12px 24px; "
        "    border: 1px solid #dee2e6; "
        "    border-bottom: none; "
        "    font-weight: 600; "
        "    font-size: 11pt; "
        "}"
        "QTabBar::tab:selected { "
        "    background-color: #ffffff; "
        "    color: #0d6efd; "
        "    border-bottom: 3px solid #0d6efd; "
        "}"
        "QTabBar::tab:hover:!selected { "
        "    background-color: #f8f9fa; "
        "}"
        "QTableWidget { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    color: #212529; "
        "    gridline-color: #dee2e6; "
        "    font-size: 10pt; "
        "    selection-background-color: #0d6efd; "
        "    selection-color: #ffffff; "
        "}"
        "QTableWidget::item { "
        "    padding: 10px; "
        "    color: #212529; "
        "}"
        "QTableWidget::item:selected { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "}"
        "QHeaderView::section { "
        "    background-color: #212529; "
        "    color: #ffffff; "
        "    padding: 12px; "
        "    border: 1px solid #495057; "
        "    font-weight: 700; "
        "    font-size: 11pt; "
        "}"
    );
    
    // Setup hotspot table
    ui->hotspotTable->setColumnCount(4);
    ui->hotspotTable->setHorizontalHeaderLabels({"ID", "Title", "Latitude", "Longitude"});
    ui->hotspotTable->horizontalHeader()->setStretchLastSection(true);
    ui->hotspotTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->hotspotTable->verticalHeader()->setDefaultSectionSize(40); // Increase row height
    ui->hotspotTable->setWordWrap(false);
    ui->hotspotTable->setTextElideMode(Qt::ElideNone);
    ui->hotspotTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Read-only
    
    // Setup catalog table
    ui->catalogTable->setColumnCount(4);
    ui->catalogTable->setHorizontalHeaderLabels({"SKU", "Name", "Unit Cost", "Priority"});
    ui->catalogTable->horizontalHeader()->setStretchLastSection(true);
    ui->catalogTable->verticalHeader()->setDefaultSectionSize(40); // Increase row height
    ui->catalogTable->setWordWrap(false);
    ui->catalogTable->setTextElideMode(Qt::ElideNone);
    ui->catalogTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Read-only (admins use Add Item button)
    
    // Setup route table (if it exists)
    if (ui->routeTable) {
        ui->routeTable->setColumnCount(5);
        ui->routeTable->setHorizontalHeaderLabels({"Route ID", "Status", "Volunteer", "Total Stops", "Hotspots"});
        ui->routeTable->horizontalHeader()->setStretchLastSection(true);
        ui->routeTable->verticalHeader()->setDefaultSectionSize(40);
        ui->routeTable->setWordWrap(false);
        ui->routeTable->setTextElideMode(Qt::ElideNone);
        ui->routeTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
        ui->routeTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    }
    
    // Connect signals
    connect(ui->verifyButton, &QPushButton::clicked, this, &AdminPanel::onVerifyHotspotClicked);
    connect(ui->rejectButton, &QPushButton::clicked, this, &AdminPanel::onRejectHotspotClicked);
    connect(ui->planRouteButton, &QPushButton::clicked, this, &AdminPanel::onPlanRouteClicked);
    connect(ui->addItemButton, &QPushButton::clicked, this, &AdminPanel::onAddCatalogItemClicked);
    connect(ui->importButton, &QPushButton::clicked, this, &AdminPanel::onImportDataClicked);
    connect(ui->exportButton, &QPushButton::clicked, this, &AdminPanel::onExportDataClicked);
    connect(ui->resetButton, &QPushButton::clicked, this, &AdminPanel::onResetDataClicked);
    
    // Connect route table double-click for assignment
    if (ui->routeTable) {
        connect(ui->routeTable, &QTableWidget::itemDoubleClicked, this, &AdminPanel::onAssignVolunteerClicked);
    }
    
    refreshData();
}

AdminPanel::~AdminPanel()
{
    delete ui;
}

void AdminPanel::refreshData() {
    // Refresh hotspots
    ui->hotspotTable->setRowCount(0);
    auto& hotspots = DataManager::instance().getHotspots();
    
    for (const auto& hotspot : hotspots) {
        int row = ui->hotspotTable->rowCount();
        ui->hotspotTable->insertRow(row);
        
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(hotspot.getId()));
        QTableWidgetItem* titleItem = new QTableWidgetItem(QString::fromStdString(hotspot.getTitle()));
        QTableWidgetItem* latItem = new QTableWidgetItem(QString::number(hotspot.getLatitude(), 'f', 4));
        QTableWidgetItem* lonItem = new QTableWidgetItem(QString::number(hotspot.getLongitude(), 'f', 4));
        
        ui->hotspotTable->setItem(row, 0, idItem);
        ui->hotspotTable->setItem(row, 1, titleItem);
        ui->hotspotTable->setItem(row, 2, latItem);
        ui->hotspotTable->setItem(row, 3, lonItem);
        
        // Resize columns to content
        ui->hotspotTable->resizeColumnToContents(0);
        ui->hotspotTable->resizeColumnToContents(1);
        ui->hotspotTable->resizeColumnToContents(2);
        ui->hotspotTable->resizeColumnToContents(3);
    }
    
    // Refresh catalog
    ui->catalogTable->setRowCount(0);
    auto& catalog = DataManager::instance().getCatalog();
    
    for (const auto& item : catalog) {
        int row = ui->catalogTable->rowCount();
        ui->catalogTable->insertRow(row);
        
        QTableWidgetItem* skuItem = new QTableWidgetItem(QString::fromStdString(item.getSku()));
        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(item.getName()));
        QTableWidgetItem* costItem = new QTableWidgetItem(QString("$%1").arg(item.getUnitCost(), 0, 'f', 2));
        QTableWidgetItem* priorityItem = new QTableWidgetItem(QString::number(item.getPriority()));
        
        ui->catalogTable->setItem(row, 0, skuItem);
        ui->catalogTable->setItem(row, 1, nameItem);
        ui->catalogTable->setItem(row, 2, costItem);
        ui->catalogTable->setItem(row, 3, priorityItem);
        
        // Resize columns to content
        ui->catalogTable->resizeColumnToContents(0);
        ui->catalogTable->resizeColumnToContents(1);
        ui->catalogTable->resizeColumnToContents(2);
        ui->catalogTable->resizeColumnToContents(3);
    }
    
    // Refresh routes
    refreshRoutes();
}

void AdminPanel::refreshRoutes() {
    if (!ui->routeTable) return; // Route table might not exist in older UI files
    
    ui->routeTable->setRowCount(0);
    auto& routes = DataManager::instance().getRoutes();
    
    for (const auto& route : routes) {
        int row = ui->routeTable->rowCount();
        ui->routeTable->insertRow(row);
        
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(route.getId()));
        QTableWidgetItem* statusItem = new QTableWidgetItem(QString::fromStdString(route.getStatus()));
        QString volunteerName = route.getVolunteer().empty() ? "Unassigned" : QString::fromStdString(route.getVolunteer());
        QTableWidgetItem* volunteerItem = new QTableWidgetItem(volunteerName);
        QTableWidgetItem* stopsItem = new QTableWidgetItem(QString::number(route.totalStops()));
        
        // Get hotspot names from stops
        QStringList hotspotNames;
        for (const auto& stop : route.getStops()) {
            // Find hotspot by ID
            auto& hotspots = DataManager::instance().getHotspots();
            for (const auto& hotspot : hotspots) {
                if (hotspot.getId() == stop.getHotspotId()) {
                    hotspotNames.append(QString::fromStdString(hotspot.getTitle()));
                    break;
                }
            }
        }
        QTableWidgetItem* hotspotsItem = new QTableWidgetItem(hotspotNames.join(", "));
        
        ui->routeTable->setItem(row, 0, idItem);
        ui->routeTable->setItem(row, 1, statusItem);
        ui->routeTable->setItem(row, 2, volunteerItem);
        ui->routeTable->setItem(row, 3, stopsItem);
        ui->routeTable->setItem(row, 4, hotspotsItem);
        
        // Resize columns
        ui->routeTable->resizeColumnToContents(0);
        ui->routeTable->resizeColumnToContents(1);
        ui->routeTable->resizeColumnToContents(2);
        ui->routeTable->resizeColumnToContents(3);
        ui->routeTable->resizeColumnToContents(4);
    }
}

void AdminPanel::onVerifyHotspotClicked() {
    auto selectedItems = ui->hotspotTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a hotspot to verify.");
        return;
    }
    
    int row = selectedItems.first()->row();
    QString idStr = ui->hotspotTable->item(row, 0)->text();
    int id = idStr.toInt();
    QString title = ui->hotspotTable->item(row, 1)->text();
    
    // Find and verify the hotspot
    auto& hotspots = DataManager::instance().getHotspots();
    bool found = false;
    for (auto& hotspot : hotspots) {
        if (hotspot.getId() == id) {
            hotspot.setVerified(true);
            found = true;
            break;
        }
    }
    
    if (found) {
        // Save hotspots to persist the verification
        DataManager::instance().saveHotspots();
        
        QMessageBox::information(this, "Hotspot Verified", 
            QString("Hotspot '%1' has been verified and is now active on the map.").arg(title));
        
        // Refresh data to update the table
        refreshData();
        
        // Note: Map will automatically refresh when user switches to Map View
        // The hotspot is now verified and will appear on the map
    } else {
        QMessageBox::warning(this, "Error", "Could not find hotspot to verify.");
    }
}

void AdminPanel::onRejectHotspotClicked() {
    auto selectedItems = ui->hotspotTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a hotspot to reject.");
        return;
    }
    
    int row = selectedItems.first()->row();
    QString idStr = ui->hotspotTable->item(row, 0)->text();
    int id = idStr.toInt();
    
    // Remove from data
    auto& hotspots = DataManager::instance().getHotspots();
    hotspots.erase(
        std::remove_if(hotspots.begin(), hotspots.end(),
            [id](const Hotspot& h) { return h.getId() == id; }),
        hotspots.end()
    );
    
    DataManager::instance().saveHotspots();
    
    QMessageBox::information(this, "Hotspot Rejected", "Hotspot has been removed.");
    refreshData();
}

void AdminPanel::onPlanRouteClicked() {
    auto selectedItems = ui->hotspotTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select hotspots to include in the route.");
        return;
    }
    
    // Get unique selected rows
    QSet<int> selectedRows;
    for (auto* item : selectedItems) {
        selectedRows.insert(item->row());
    }
    
    // Create route plan with unique ID
    auto& routes = DataManager::instance().getRoutes();
    int routeId = routes.empty() ? 1 : routes.back().getId() + 1;
    RoutePlan route(routeId, "");
    
    // Add selected hotspots to route
    QStringList hotspotNames;
    auto& hotspots = DataManager::instance().getHotspots();
    
    int order = 1;
    for (int row : selectedRows) {
        if (row >= 0 && row < static_cast<int>(hotspots.size())) {
            const auto& hotspot = hotspots[row];
            hotspotNames.append(QString::fromStdString(hotspot.getTitle()));
            
            // Create stop and add to route
            Stop stop;
            stop.setHotspotId(hotspot.getId());
            stop.setOrder(order++);
            stop.setNote("Hotspot: " + hotspot.getTitle());
            route.addStops(stop);
        }
    }
    
    // Store route in DataManager
    DataManager::instance().addRoute(route);
    
    QString routeInfo = QString(
        "Route Plan Created Successfully!\n"
        "===============================\n\n"
        "Route ID: %1\n"
        "Status: %2\n"
        "Total Stops: %3\n\n"
        "Hotspots in route:\n%4\n\n"
        "Route has been saved and is ready for volunteer assignment.\n"
        "View it in the Route Dashboard tab."
    ).arg(route.getId())
     .arg(QString::fromStdString(route.getStatus()))
     .arg(route.totalStops())
     .arg(hotspotNames.join("\n"));
    
    QMessageBox::information(this, "Route Planned", routeInfo);
    refreshData(); // Refresh to show route in dashboard
}

void AdminPanel::onAddCatalogItemClicked() {
    bool ok;
    QString sku = QInputDialog::getText(this, "Add Catalog Item", "SKU:", QLineEdit::Normal, "", &ok);
    if (!ok || sku.isEmpty()) return;
    
    QString name = QInputDialog::getText(this, "Add Catalog Item", "Name:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty()) return;
    
    double cost = QInputDialog::getDouble(this, "Add Catalog Item", "Unit Cost:", 0.0, 0.0, 10000.0, 2, &ok);
    if (!ok) return;
    
    int priority = QInputDialog::getInt(this, "Add Catalog Item", "Priority (1-10):", 5, 1, 10, 1, &ok);
    if (!ok) return;
    
    // Add to catalog
    CatalogItem newItem(sku.toStdString(), name.toStdString(), cost, priority);
    DataManager::instance().addCatalogItem(newItem);
    
    QMessageBox::information(this, "Success", "Catalog item added successfully.");
    refreshData();
}

void AdminPanel::onImportDataClicked() {
    QString filename = QFileDialog::getOpenFileName(this, "Import Data", 
        "", "CSV Files (*.csv);;All Files (*)");
    
    if (filename.isEmpty()) {
        return;
    }
    
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Import Failed", "Could not open file for reading.");
        return;
    }
    
    QTextStream in(&file);
    QString header = in.readLine(); // Skip header
    
    int imported = 0;
    if (header.contains("latitude") || header.contains("id")) {
        // Import hotspots
        while (!in.atEnd()) {
            QString line = in.readLine();
            QStringList parts = line.split(',');
            if (parts.size() >= 4) {
                Hotspot h;
                h.setId(parts[0].toInt());
                h.setTitle(parts[1].toStdString());
                h.setLatLon(parts[2].toDouble(), parts[3].toDouble());
                DataManager::instance().addHotspot(h);
                imported++;
            }
        }
        QMessageBox::information(this, "Import Successful", 
            QString("Imported %1 hotspots from file.").arg(imported));
    } else {
        QMessageBox::warning(this, "Import Error", 
            "Unrecognized file format. Please use a valid CSV file.");
    }
    
    file.close();
    refreshData();
}

void AdminPanel::onExportDataClicked() {
    QString filename = QFileDialog::getSaveFileName(this, "Export Comprehensive Data", 
        "comprehensive_data_export.csv", "CSV Files (*.csv)");
    
    if (filename.isEmpty()) {
        return;
    }
    
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::critical(this, "Export Failed", "Could not create export file.");
        return;
    }
    
    QTextStream out(&file);
    
    // Export 1: Overall Impact Summary
    auto& ledger = DataManager::instance().getImpactLedger();
    out << "=== OVERALL IMPACT SUMMARY ===\n";
    out << "Total Donations,People Fed\n";
    out << ledger.getTotalDonations() << "," << ledger.getPeopleFed() << "\n\n";
    
    // Export 2: All Donations with Donor Information
    out << "=== ALL DONATIONS ===\n";
    out << "ID,Date,Donor,Type,Amount,Impact (People Fed)\n";
    auto& donations = DataManager::instance().getDonationRepository().getAll();
    for (const auto& donation : donations) {
        QString type = (donation.getKind() == DonationKind::Monetary) ? "Monetary" : "In-Kind";
        std::string donor = DataManager::instance().getDonationRepository().getDonorUsername(donation.getId());
        out << donation.getId() << ","
            << QString::fromStdString(donation.getDate()) << ","
            << QString::fromStdString(donor) << ","
            << type << ","
            << donation.totalValue() << ","
            << donation.computeImpact() << "\n";
    }
    
    // Export 3: Donations by Donor
    out << "\n=== DONATIONS BY DONOR ===\n";
    out << "Donor,Total Donations,Total Amount,Total Impact\n";
    std::map<std::string, std::pair<std::pair<int, double>, int>> donorStats; // username -> ((count, total amount), total impact)
    for (const auto& donation : donations) {
        std::string donor = DataManager::instance().getDonationRepository().getDonorUsername(donation.getId());
        donorStats[donor].first.first += 1; // count
        donorStats[donor].first.second += donation.totalValue(); // total amount
        donorStats[donor].second += donation.computeImpact(); // total impact
    }
    for (const auto& kv : donorStats) {
        const std::string& donor = kv.first;
        const auto& stats = kv.second;
        out << QString::fromStdString(donor) << ","
            << stats.first.first << "," // count
            << stats.first.second << "," // total amount
            << stats.second << "\n"; // total impact
    }
    
    // Export 4: Hotspot Information
    out << "\n=== HOTSPOTS ===\n";
    out << "ID,Title,Latitude,Longitude,Demand Score\n";
    auto& hotspots = DataManager::instance().getHotspots();
    for (const auto& hotspot : hotspots) {
        out << hotspot.getId() << ","
            << QString::fromStdString(hotspot.getTitle()) << ","
            << hotspot.getLatitude() << ","
            << hotspot.getLongitude() << ","
            << hotspot.getDemandScore() << "\n";
    }
    
    // Export 5: Routes
    out << "\n=== ROUTES ===\n";
    out << "Route ID,Status,Total Stops,Created At\n";
    auto& routes = DataManager::instance().getRoutes();
    for (const auto& route : routes) {
        out << route.getId() << ","
            << QString::fromStdString(route.getStatus()) << ","
            << route.totalStops() << ","
            << QString::fromStdString(route.getCreatedAt()) << "\n";
    }
    
    // Export 6: Registered Users Summary
    out << "\n=== REGISTERED USERS ===\n";
    out << "Username,Role\n";
    auto& signup = DataManager::instance().getSignUp();
    auto allUsers = signup.getUsers();
    for (const auto& kv : allUsers) {
        const std::string& username = kv.first;
        const auto& userData = kv.second; // pair of (password, role)
        out << QString::fromStdString(username) << ","
            << QString::fromStdString(userData.second) << "\n"; // role
    }
    
    file.close();
    
    QMessageBox::information(this, "Export Successful", 
        QString("Comprehensive data exported to:\n%1\n\n"
                "Includes:\n"
                "- Overall Impact Summary\n"
                "- All Donations with Donor Info\n"
                "- Donations by Donor\n"
                "- Hotspot Information\n"
                "- Route Information\n"
                "- Registered Users").arg(filename));
}

void AdminPanel::onAssignVolunteerClicked() {
    auto selectedItems = ui->routeTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a route to assign to a volunteer.");
        return;
    }
    
    int row = selectedItems.first()->row();
    int routeId = ui->routeTable->item(row, 0)->text().toInt();
    
    // Get volunteer name
    bool ok;
    QString volunteerName = QInputDialog::getText(this, "Assign Volunteer", 
        "Enter volunteer name:", QLineEdit::Normal, "", &ok);
    
    if (!ok || volunteerName.isEmpty()) {
        return;
    }
    
    // Find and update route status and assign volunteer
    auto& routes = DataManager::instance().getRoutes();
    for (auto& route : routes) {
        if (route.getId() == routeId) {
            route.setStatus("assigned");
            route.setVolunteer(volunteerName.toStdString()); // Store volunteer name
            DataManager::instance().saveRoutes(); // Save immediately
            break;
        }
    }
    
    QMessageBox::information(this, "Volunteer Assigned", 
        QString("Route %1 has been assigned to volunteer: %2").arg(routeId).arg(volunteerName));
    
    refreshRoutes();
}

void AdminPanel::onResetDataClicked() {
    auto reply = QMessageBox::question(this, "Reset All Data", 
        "WARNING: This will delete ALL data including:\n"
        "- All donations\n"
        "- All hotspots (except defaults)\n"
        "- All routes\n"
        "- All custom catalog items\n\n"
        "This action cannot be undone!\n\n"
        "Are you sure you want to reset everything to defaults?",
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        DataManager::instance().resetToDefaults();
        QMessageBox::information(this, "Reset Complete", 
            "All data has been reset to default values.\n"
            "Default hotspots and catalog items have been restored.");
        refreshData();
        refreshRoutes();
    }
}
