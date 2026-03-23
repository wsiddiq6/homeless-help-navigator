#include "mapview.h"
#include "ui_mapview.h"
#include "datamanager.h"
#include "Report.h"
#include "CatalogItem.h"
#include "impactdialog.h"
#include "RoutePlan.h"
#include "Stop.h"
#include "SessionManager.h"
#include <QMessageBox>
#include <QMouseEvent>
#include <QEvent>
#include <QTransform>
#include <algorithm>
#include <QGraphicsItem>
#include <QGraphicsRectItem>
#include <QGraphicsTextItem>
#include <QGraphicsLineItem>
#include <QFileDialog>
#include <QFileInfo>
#include <QBrush>
#include <QPen>
#include <cmath>
#include <QDebug>

MapView::MapView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::MapView)
    , mapScene_(new QGraphicsScene(this))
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
        "QListWidget { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 6px; "
        "    color: #212529; "
        "    font-size: 10pt; "
        "    padding: 5px; "
        "    selection-background-color: #0d6efd; "
        "    selection-color: #ffffff; "
        "}"
        "QListWidget::item { "
        "    padding: 10px 8px; "
        "    border-bottom: 1px solid #e9ecef; "
        "    color: #212529; "
        "    min-height: 25px; "
        "}"
        "QListWidget::item:selected { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "}"
        "QListWidget::item:hover:!selected { "
        "    background-color: #f8f9fa; "
        "}"
        "QPushButton { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "    border: none; "
        "    padding: 12px; "
        "    border-radius: 6px; "
        "    font-weight: 600; "
        "    font-size: 11pt; "
        "    min-height: 20px; "
        "}"
        "QPushButton:hover { "
        "    background-color: #0b5ed7; "
        "}"
        "QPushButton:pressed { "
        "    background-color: #0a58ca; "
        "}"
        "QPushButton:checked { "
        "    background-color: #198754; "
        "}"
        "QLineEdit, QTextEdit { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 6px; "
        "    padding: 8px; "
        "    color: #212529; "
        "    font-size: 11pt; "
        "}"
        "QLineEdit:focus, QTextEdit:focus { "
        "    border: 2px solid #0d6efd; "
        "    background-color: #f8f9fa; "
        "}"
    );
    
    // Setup graphics view
    ui->mapGraphicsView->setScene(mapScene_);
    ui->mapGraphicsView->setRenderHint(QPainter::Antialiasing);
    ui->mapGraphicsView->setMouseTracking(true);
    
    // Connect scene selection changes to detect hotspot clicks
    connect(mapScene_, &QGraphicsScene::selectionChanged, [this]() {
        QList<QGraphicsItem*> selected = mapScene_->selectedItems();
        if (!selected.isEmpty()) {
            QGraphicsItem* item = selected.first();
            if (item->type() == QGraphicsEllipseItem::Type) {
                int hotspotId = item->data(0).toInt();
                if (hotspotId > 0) {
                    onHotspotClicked(hotspotId);
                    // Clear selection after handling
                    item->setSelected(false);
                }
            }
        }
    });
    
    // Hide report form initially
    ui->reportFormWidget->setVisible(false);
    
    // Style the report form for better visibility
    ui->reportFormWidget->setStyleSheet(
        "QLineEdit, QTextEdit { "
        "    background-color: white; "
        "    border: 2px solid #bdc3c7; "
        "    border-radius: 4px; "
        "    padding: 5px; "
        "    color: #2c3e50; "
        "    font-size: 10pt; "
        "}"
        "QLineEdit:focus, QTextEdit:focus { "
        "    border: 2px solid #3498db; "
        "}"
        "QLabel { "
        "    color: #2c3e50; "
        "    font-weight: bold; "
        "}"
    );
    
    // Connect signals
    connect(ui->reportHotspotButton, &QPushButton::clicked, this, &MapView::onReportHotspotClicked);
    connect(ui->submitReportButton, &QPushButton::clicked, this, &MapView::onSubmitReportClicked);
    connect(ui->cancelReportButton, &QPushButton::clicked, this, &MapView::onCancelReportClicked);
    connect(ui->viewImpactButton, &QPushButton::clicked, this, &MapView::onViewImpactClicked);
    connect(ui->toggleLowIncomeButton, &QPushButton::toggled, this, &MapView::onToggleLowIncomeOverlay);
    connect(ui->hotspotListWidget, &QListWidget::itemSelectionChanged, this, &MapView::onHotspotListSelectionChanged);
    connect(ui->attachMediaButton, &QPushButton::clicked, this, &MapView::onAttachMediaClicked);
    
    // Connect route visibility toggle (only for volunteers and admins, hidden for visitors and donors)
    if (ui->toggleRoutesButton) {
        // Hide route button for donors and visitors
        if (SessionManager::instance().isDonor() || 
            SessionManager::instance().getRole() == SessionManager::UserRole::None) {
            ui->toggleRoutesButton->setVisible(false);
        } else {
            connect(ui->toggleRoutesButton, &QPushButton::toggled, this, &MapView::onToggleRouteView);
            // By default, routes are NOT shown
            ui->toggleRoutesButton->setChecked(false);
            routesVisible_ = false;
            
            // Update button text based on role
            if (SessionManager::instance().isVolunteer()) {
                ui->toggleRoutesButton->setText("Show My Routes");
            } else {
                ui->toggleRoutesButton->setText("Show Routes");
            }
        }
    }
    
    // Install event filter for map clicks (for coordinate selection and route creation)
    ui->mapGraphicsView->viewport()->installEventFilter(this);
    
    setupMap();
    updateMapBounds(); // Initialize bounds
    refreshHotspots();
    // Routes are not drawn by default (user must toggle to show them)
}

MapView::~MapView()
{
    delete ui;
}

void MapView::setupMap() {
    // Create a simple grid-based map background
    mapScene_->clear();
    
    // Set scene size (increased for better visibility)
    mapScene_->setSceneRect(0, 0, 1000, 700);
    
    // Draw background with better contrast
    QBrush bgBrush(QColor(245, 250, 255)); // Very light blue-white
    mapScene_->setBackgroundBrush(bgBrush);
    
    // Draw grid lines (colorblind-friendly)
    QPen gridPen(QColor(200, 200, 200), 1, Qt::DotLine);
    for (int x = 0; x <= 1000; x += 100) {
        mapScene_->addLine(x, 0, x, 700, gridPen);
    }
    for (int y = 0; y <= 700; y += 70) {
        mapScene_->addLine(0, y, 1000, y, gridPen);
    }
    
    // Add title with better visibility
    QGraphicsTextItem* title = mapScene_->addText("City Hotspot Map");
    QFont titleFont = title->font();
    titleFont.setPointSize(12);
    titleFont.setBold(true);
    title->setFont(titleFont);
    title->setDefaultTextColor(QColor(50, 50, 50)); // Dark gray for visibility
    title->setPos(220, 10);
}

QPointF MapView::latLonToScenePos(double lat, double lon) {
    // Convert lat/lon to scene coordinates (map size: 1000x700)
    double x = ((lon - minLon_) / (maxLon_ - minLon_)) * 1000;
    double y = ((maxLat_ - lat) / (maxLat_ - minLat_)) * 700;
    return QPointF(x, y);
}

QPointF MapView::scenePosToLatLon(const QPointF& scenePos) {
    double lon = minLon_ + (scenePos.x() / 1000.0) * (maxLon_ - minLon_);
    double lat = maxLat_ - (scenePos.y() / 700.0) * (maxLat_ - minLat_);
    return QPointF(lat, lon);
}

void MapView::updateMapBounds() {
    auto& hotspots = DataManager::instance().getHotspots();
    
    if (hotspots.empty()) {
        // Use default bounds if no hotspots
        minLat_ = 43.62;
        maxLat_ = 43.68;
        minLon_ = -79.42;
        maxLon_ = -79.36;
        return;
    }
    
    // Find min/max lat/lon from all hotspots
    minLat_ = hotspots[0].getLatitude();
    maxLat_ = hotspots[0].getLatitude();
    minLon_ = hotspots[0].getLongitude();
    maxLon_ = hotspots[0].getLongitude();
    
    for (const auto& hotspot : hotspots) {
        double lat = hotspot.getLatitude();
        double lon = hotspot.getLongitude();
        
        if (lat < minLat_) minLat_ = lat;
        if (lat > maxLat_) maxLat_ = lat;
        if (lon < minLon_) minLon_ = lon;
        if (lon > maxLon_) maxLon_ = lon;
    }
    
    // Add padding (10% on each side)
    double latPadding = (maxLat_ - minLat_) * 0.1;
    double lonPadding = (maxLon_ - minLon_) * 0.1;
    
    minLat_ -= latPadding;
    maxLat_ += latPadding;
    minLon_ -= lonPadding;
    maxLon_ += lonPadding;
    
    // Ensure minimum bounds (at least 0.1 degree span)
    if (maxLat_ - minLat_ < 0.1) {
        double centerLat = (minLat_ + maxLat_) / 2.0;
        minLat_ = centerLat - 0.05;
        maxLat_ = centerLat + 0.05;
    }
    if (maxLon_ - minLon_ < 0.1) {
        double centerLon = (minLon_ + maxLon_) / 2.0;
        minLon_ = centerLon - 0.05;
        maxLon_ = centerLon + 0.05;
    }
}

void MapView::drawHotspots() {
    // Remove existing hotspot markers (keep grid, background, and overlay)
    QList<QGraphicsItem*> items = mapScene_->items();
    for (auto* item : items) {
        if (item->type() == QGraphicsEllipseItem::Type && item->data(1).toString() != "lowIncomeOverlay") {
            mapScene_->removeItem(item);
            delete item;
        }
        if (item->type() == QGraphicsTextItem::Type && item->data(0).toInt() > 0) {
            // Remove hotspot labels (identified by having hotspot ID in data)
            mapScene_->removeItem(item);
            delete item;
        }
    }
    
    // Draw hotspots (show all hotspots, but verified ones are more prominent)
    auto& hotspots = DataManager::instance().getHotspots();
    
    for (const auto& hotspot : hotspots) {
        // Show all hotspots on the map
        QPointF pos = latLonToScenePos(hotspot.getLatitude(), hotspot.getLongitude());
        
        // Create marker (colorblind-friendly colors)
        // Clamp radius between 8 and 20 for consistent sizing
        int radius = 8 + (hotspot.getDemandScore() / 2);
        if (radius < 8) radius = 8;
        if (radius > 20) radius = 20;
        
        // Check if hotspot is selected for route creation (admin only)
        bool isSelected = false;
        if (SessionManager::instance().isAdmin()) {
            isSelected = std::find(selectedHotspotsForRoute_.begin(), 
                                  selectedHotspotsForRoute_.end(), 
                                  hotspot.getId()) != selectedHotspotsForRoute_.end();
        }
        
        // Color based on verification status and selection
        QColor markerColor;
        if (isSelected) {
            markerColor = QColor(0, 200, 0); // Green if selected for route
        } else if (hotspot.isVerified()) {
            markerColor = QColor(255, 140, 0); // Orange for verified hotspots
        } else {
            markerColor = QColor(200, 200, 200); // Gray for unverified hotspots
        }
        int penWidth = isSelected ? 3 : (hotspot.isVerified() ? 2 : 1);
        
        QGraphicsEllipseItem* marker = mapScene_->addEllipse(
            pos.x() - radius, pos.y() - radius,
            radius * 2, radius * 2,
            QPen(QColor(0, 0, 0), penWidth),
            QBrush(markerColor)
        );
        
        marker->setFlag(QGraphicsItem::ItemIsSelectable);
        marker->setData(0, hotspot.getId()); // Store hotspot ID
        
        // Add label with white text and dark background for better visibility
        QGraphicsTextItem* label = mapScene_->addText(QString::fromStdString(hotspot.getTitle()));
        QFont labelFont = label->font();
        labelFont.setPointSize(10);
        labelFont.setBold(true);
        label->setFont(labelFont);
        label->setDefaultTextColor(QColor(255, 255, 255)); // White text
        
        // Calculate text position first to get bounding rect
        QPointF textPos(pos.x() + radius + 5, pos.y() - 10);
        label->setPos(textPos);
        
        // Add semi-transparent dark background rectangle for text readability
        QRectF textRect = label->boundingRect();
        textRect.translate(textPos);
        QGraphicsRectItem* textBg = mapScene_->addRect(
            textRect.adjusted(-2, -2, 2, 2),
            QPen(QColor(50, 50, 50, 220), 1),
            QBrush(QColor(50, 50, 50, 220))
        );
        textBg->setZValue(1); // Behind text but above map
        label->setZValue(2); // Above background
        label->setData(0, hotspot.getId()); // Store hotspot ID for cleanup
    }
    
    // Connect list widget clicks
    connect(ui->hotspotListWidget, &QListWidget::itemDoubleClicked, [this](QListWidgetItem* item) {
        // Extract hotspot ID from item text (simplified - would need better parsing)
        int index = ui->hotspotListWidget->row(item);
        auto& hotspots = DataManager::instance().getHotspots();
        if (index >= 0 && index < static_cast<int>(hotspots.size())) {
            onHotspotClicked(hotspots[index].getId());
        }
    });
    
    // Connect graphics view mouse clicks
    connect(ui->mapGraphicsView, &QGraphicsView::customContextMenuRequested, [this](const QPoint& pos) {
        Q_UNUSED(pos);
        // Handle context menu if needed
    });
}

void MapView::refreshHotspots() {
    updateMapBounds(); // Update bounds before drawing
    drawHotspots();
    
    // Update hotspot list
    ui->hotspotListWidget->clear();
    auto& hotspots = DataManager::instance().getHotspots();
    
    for (const auto& hotspot : hotspots) {
        QString itemText = QString("%1\nDemand Score: %2")
            .arg(QString::fromStdString(hotspot.getTitle()))
            .arg(hotspot.getDemandScore());
        QListWidgetItem* item = new QListWidgetItem(itemText);
        item->setToolTip(QString("Click to view details and essentials for %1")
                        .arg(QString::fromStdString(hotspot.getTitle())));
        ui->hotspotListWidget->addItem(item);
    }
    
    // Update essentials list for first hotspot if available
    if (!hotspots.empty()) {
        updateEssentialsList(hotspots[0].getId());
    }
}

void MapView::onReportHotspotClicked() {
    ui->reportFormWidget->setVisible(true);
    ui->reportTitleEdit->clear();
    ui->reportLatEdit->clear();
    ui->reportLonEdit->clear();
    ui->reportDetailsEdit->clear();
    
    // Show helpful message
    QMessageBox::information(this, "Select Location", 
        "Click anywhere on the map to set the hotspot location.\n"
        "The latitude and longitude will be automatically filled in.");
}

void MapView::onSubmitReportClicked() {
    // Validate input
    if (ui->reportTitleEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter a hotspot title.");
        return;
    }
    
    bool latOk, lonOk;
    double lat = ui->reportLatEdit->text().toDouble(&latOk);
    double lon = ui->reportLonEdit->text().toDouble(&lonOk);
    
    if (!latOk || !lonOk) {
        QMessageBox::warning(this, "Input Error", "Please enter valid latitude and longitude values.");
        return;
    }
    
    // Create new hotspot (unverified by default, needs admin verification)
    Hotspot newHotspot;
    auto& hotspots = DataManager::instance().getHotspots();
    int newId = hotspots.empty() ? 1 : hotspots.back().getId() + 1;
    
    newHotspot.setId(newId);
    newHotspot.setTitle(ui->reportTitleEdit->text().toStdString());
    newHotspot.setLatLon(lat, lon);
    newHotspot.setVerified(false); // New hotspots are unverified until admin verifies them
    
    // Add report to generate demand score
    Report report;
    // Attach media if provided
    if (!attachedMediaPath_.empty()) {
        report.attachMedia(attachedMediaPath_);
    }
    
    // Add some default needs based on details
    QString details = ui->reportDetailsEdit->toPlainText().toLower();
    if (details.contains("food") || details.contains("hunger")) {
        newHotspot.addNeed(CatalogItem("FOOD001", "Canned Soup", 2.50, 10));
    }
    if (details.contains("cloth") || details.contains("warm") || details.contains("jacket")) {
        newHotspot.addNeed(CatalogItem("CLOTH001", "Winter Jacket", 50.00, 10));
    }
    if (details.contains("hygiene") || details.contains("soap")) {
        newHotspot.addNeed(CatalogItem("HYGIENE001", "Soap Bar", 1.50, 7));
    }
    
    // Add the report to calculate demand score
    newHotspot.addReport(report);
    
    // Add to data manager
    DataManager::instance().addHotspot(newHotspot);
    
    QMessageBox::information(this, "Success", 
        "Hotspot reported successfully! It will be reviewed by administrators.");
    
    // Remove temporary marker if it exists
    QList<QGraphicsItem*> items = mapScene_->items();
    for (auto* item : items) {
        if (item->data(1).toString() == "tempMarker") {
            mapScene_->removeItem(item);
            delete item;
        }
    }
    
    // Hide form and refresh
    ui->reportFormWidget->setVisible(false);
    ui->mediaFileNameLabel->setText("No file selected");
    attachedMediaPath_.clear();
    updateMapBounds(); // Update bounds to include new hotspot
    refreshHotspots();
}

void MapView::onCancelReportClicked() {
    // Remove temporary marker if it exists
    QList<QGraphicsItem*> items = mapScene_->items();
    for (auto* item : items) {
        if (item->data(1).toString() == "tempMarker") {
            mapScene_->removeItem(item);
            delete item;
        }
    }
    
    ui->reportFormWidget->setVisible(false);
    ui->reportTitleEdit->clear();
    ui->reportLatEdit->clear();
    ui->reportLonEdit->clear();
    ui->reportDetailsEdit->clear();
    ui->mediaFileNameLabel->setText("No file selected");
    attachedMediaPath_.clear();
}

void MapView::onAttachMediaClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, 
        "Attach Media File", "", 
        "Image Files (*.png *.jpg *.jpeg *.bmp *.gif);;All Files (*.*)");
    
    if (!fileName.isEmpty()) {
        ui->mediaFileNameLabel->setText(QFileInfo(fileName).fileName());
        // Store the file path for later use in report submission
        attachedMediaPath_ = fileName.toStdString();
    }
}

void MapView::onHotspotClicked(int hotspotId) {
    auto& hotspots = DataManager::instance().getHotspots();
    
    for (const auto& hotspot : hotspots) {
        if (hotspot.getId() == hotspotId) {
            // Get recommended essentials for this hotspot
            auto needsList = hotspot.currentNeeds();
            QString needsText = "No specific needs listed";
            
            if (needsList.size() > 0) {
                QStringList needs;
                for (size_t i = 0; i < needsList.size(); ++i) {
                    QString item = QString::fromStdString(needsList.get(i));
                    QStringList parts = item.split(',');
                    if (parts.size() >= 2) {
                        needs.append("• " + parts[1]); // Get item name
                    } else {
                        needs.append("• " + item);
                    }
                }
                needsText = needs.join("<br>");
            } else {
                // Show default recommended items from catalog
                auto& catalog = DataManager::instance().getCatalog();
                QStringList defaultNeeds;
                for (size_t i = 0; i < catalog.size() && i < 5; ++i) {
                    defaultNeeds.append("• " + QString::fromStdString(catalog[i].getName()));
                }
                if (!defaultNeeds.isEmpty()) {
                    needsText = defaultNeeds.join("<br>");
                }
            }
            
            QString details = QString(
                "<html><body>"
                "<h3>%1</h3>"
                "<p><b>Location:</b> %2, %3</p>"
                "<p><b>Demand Score:</b> %4</p>"
                "<p><b>Recommended Essentials:</b></p>"
                "<p>%5</p>"
                "</body></html>"
            ).arg(QString::fromStdString(hotspot.getTitle()))
             .arg(hotspot.getLatitude(), 0, 'f', 4)
             .arg(hotspot.getLongitude(), 0, 'f', 4)
             .arg(hotspot.getDemandScore())
             .arg(needsText);
            
            QMessageBox::information(this, "Hotspot Details", details);
            updateEssentialsList(hotspotId);
            break;
        }
    }
}

void MapView::onViewImpactClicked() {
    double totalDonations = 0.0;
    int totalPeopleFed = 0;
    
    // For admins, show overall impact; for others, show their personal impact
    if (SessionManager::instance().isAdmin()) {
        auto& ledger = DataManager::instance().getImpactLedger();
        totalDonations = ledger.getTotalDonations();
        totalPeopleFed = ledger.getPeopleFed();
    } else {
        // Calculate personal impact for visitor, donor, or volunteer
        std::string username = SessionManager::instance().getUsername();
        
        // Only calculate if user is logged in (not a pure visitor)
        if (!username.empty() && SessionManager::instance().isLoggedIn()) {
            auto& donationRepo = DataManager::instance().getDonationRepository();
            auto userDonations = donationRepo.getDonationsByUser(username);
            
            for (const auto& donation : userDonations) {
                totalDonations += donation.totalValue();
                totalPeopleFed += donation.computeImpact();
            }
        }
        // For visitors (not logged in), show zero impact
    }
    
    // Use custom dialog for better appearance
    ImpactDialog dialog(totalDonations, totalPeopleFed, this);
    dialog.exec();
}

void MapView::onToggleLowIncomeOverlay(bool checked) {
    lowIncomeOverlayVisible_ = checked;
    if (checked) {
        ui->toggleLowIncomeButton->setText("Hide Low Income Overlay");
    } else {
        ui->toggleLowIncomeButton->setText("Show Low Income Overlay");
    }
    drawLowIncomeOverlay();
    drawHotspots(); // Redraw hotspots on top
}

void MapView::drawLowIncomeOverlay() {
    if (!lowIncomeOverlayVisible_) {
        // Remove overlay items
        QList<QGraphicsItem*> items = mapScene_->items();
        for (auto* item : items) {
            if (item->data(1).toString() == "lowIncomeOverlay") {
                mapScene_->removeItem(item);
                delete item;
            }
        }
        return;
    }
    
    // Draw low-income area overlay based on actual hotspot locations
    // Low-income areas are typically near hotspots
    QBrush overlayBrush(QColor(255, 193, 7, 120)); // Semi-transparent amber/yellow
    QPen overlayPen(QColor(255, 152, 0, 180), 2, Qt::DashLine);
    
    auto& hotspots = DataManager::instance().getHotspots();
    
    // Create zones around each hotspot (representing low-income areas)
    for (const auto& hotspot : hotspots) {
        QPointF pos = latLonToScenePos(hotspot.getLatitude(), hotspot.getLongitude());
        
        // Create a zone around the hotspot (larger area representing low-income neighborhood)
        QRectF zone(pos.x() - 80, pos.y() - 60, 160, 120);
        QGraphicsRectItem* overlayItem = mapScene_->addRect(zone, overlayPen, overlayBrush);
        overlayItem->setData(1, "lowIncomeOverlay");
        overlayItem->setZValue(0); // Behind hotspots
        
        // Add zone label
        QGraphicsTextItem* zoneLabel = mapScene_->addText(
            QString("Low Income Zone\n(near %1)").arg(QString::fromStdString(hotspot.getTitle()))
        );
        zoneLabel->setDefaultTextColor(QColor(184, 134, 11)); // Dark amber
        QFont labelFont = zoneLabel->font();
        labelFont.setPointSize(8);
        labelFont.setBold(true);
        zoneLabel->setFont(labelFont);
        zoneLabel->setPos(pos.x() - 70, pos.y() - 50);
        zoneLabel->setData(1, "lowIncomeOverlay");
    }
    
    // Add main legend label
    QGraphicsTextItem* label = mapScene_->addText("Low Income Areas (Overlay)");
    label->setDefaultTextColor(QColor(184, 134, 11)); // Dark amber
    QFont mainFont = label->font();
    mainFont.setPointSize(10);
    mainFont.setBold(true);
    label->setFont(mainFont);
    label->setPos(10, 10);
    label->setData(1, "lowIncomeOverlay");
    
    // Add background for label
    QGraphicsRectItem* labelBg = mapScene_->addRect(
        label->boundingRect().adjusted(-5, -3, 5, 3).translated(10, 10),
        QPen(QColor(255, 255, 255, 200), 1),
        QBrush(QColor(255, 255, 255, 220))
    );
    labelBg->setZValue(1);
    labelBg->setData(1, "lowIncomeOverlay");
    label->setZValue(2);
}

void MapView::drawRoutes() {
    // Remove existing route items
    QList<QGraphicsItem*> items = mapScene_->items();
    for (auto* item : items) {
        if (item->data(1).toString() == "route") {
            mapScene_->removeItem(item);
            delete item;
        }
    }
    
    // Don't draw if routes are hidden
    if (!routesVisible_) {
        return;
    }
    
    // Draw routes
    auto& routes = DataManager::instance().getRoutes();
    std::string currentUser = SessionManager::instance().getUsername();
    bool isAdmin = SessionManager::instance().isAdmin();
    bool isVolunteer = (SessionManager::instance().getRole() == SessionManager::UserRole::Volunteer);
    auto& hotspots = DataManager::instance().getHotspots();
    
    qDebug() << "Drawing routes - Total routes:" << routes.size() << "isAdmin:" << isAdmin << "isVolunteer:" << isVolunteer << "currentUser:" << QString::fromStdString(currentUser);
    
    int routesDrawn = 0;
    for (const auto& route : routes) {
        if (route.getStatus() == "completed") {
            qDebug() << "Skipping completed route" << route.getId();
            continue; // Don't draw completed routes
        }
        
        // Filter routes based on user role:
        // - Admin: show all routes (including unassigned)
        // - Volunteer: show only routes assigned to them
        // - Others: don't show routes (handled by button visibility)
        if (isVolunteer) {
            // Volunteers only see routes assigned to them
            std::string routeVolunteer = route.getVolunteer();
            qDebug() << "Route" << route.getId() << "volunteer:" << QString::fromStdString(routeVolunteer) << "currentUser:" << QString::fromStdString(currentUser);
            if (routeVolunteer != currentUser) {
                qDebug() << "Skipping route" << route.getId() << "- not assigned to this volunteer";
                continue; // Skip routes not assigned to this volunteer
            }
        } else if (!isAdmin) {
            // Non-admin, non-volunteer users shouldn't see routes
            continue;
        }
        // Admins see all routes (no filtering)
        
        const auto& stops = route.getStops();
        if (stops.empty()) {
            qDebug() << "Skipping route" << route.getId() << "- no stops";
            continue;
        }
        
        qDebug() << "Drawing route" << route.getId() << "with" << stops.size() << "stops";
        
        // Draw lines connecting stops
        QPointF prevPos;
        bool first = true;
        
        for (const auto& stop : stops) {
            // Find hotspot for this stop
            QPointF currentPos;
            bool found = false;
            
            for (const auto& hotspot : hotspots) {
                if (hotspot.getId() == stop.getHotspotId()) {
                    currentPos = latLonToScenePos(hotspot.getLatitude(), hotspot.getLongitude());
                    found = true;
                    break;
                }
            }
            
            if (!found) {
                qDebug() << "Hotspot not found for stop hotspotId:" << stop.getHotspotId();
                continue;
            }
            
            if (!first) {
                // Draw line from previous stop to current stop
                QPen routePen(QColor(0, 100, 200), 3, Qt::DashLine);
                QGraphicsLineItem* line = mapScene_->addLine(
                    prevPos.x(), prevPos.y(),
                    currentPos.x(), currentPos.y(),
                    routePen
                );
                line->setData(1, "route");
                line->setZValue(0.5);
            }
            
            // Draw route stop marker
            QBrush routeBrush(QColor(0, 100, 200));
            QPen routePen(QColor(0, 50, 150), 2);
            QGraphicsEllipseItem* marker = mapScene_->addEllipse(
                currentPos.x() - 6, currentPos.y() - 6, 12, 12,
                routePen, routeBrush
            );
            marker->setData(1, "route");
            marker->setZValue(1.5);
            
            // Add route number label
            QGraphicsTextItem* routeLabel = mapScene_->addText(QString::number(stop.getOrder()));
            routeLabel->setDefaultTextColor(QColor(255, 255, 255));
            QFont routeFont = routeLabel->font();
            routeFont.setPointSize(8);
            routeFont.setBold(true);
            routeLabel->setFont(routeFont);
            routeLabel->setPos(currentPos.x() - 4, currentPos.y() - 6);
            routeLabel->setData(1, "route");
            routeLabel->setZValue(1.6);
            
            prevPos = currentPos;
            first = false;
        }
        
        routesDrawn++;
        
        // Add route ID label at start
        if (!stops.empty()) {
            const auto& firstStop = stops[0];
            QPointF startPos;
            for (const auto& hotspot : hotspots) {
                if (hotspot.getId() == firstStop.getHotspotId()) {
                    startPos = latLonToScenePos(hotspot.getLatitude(), hotspot.getLongitude());
                    break;
                }
            }
            
            QGraphicsTextItem* routeIdLabel = mapScene_->addText(
                QString("Route %1").arg(route.getId())
            );
            routeIdLabel->setDefaultTextColor(QColor(0, 50, 150));
            QFont idFont = routeIdLabel->font();
            idFont.setPointSize(9);
            idFont.setBold(true);
            routeIdLabel->setFont(idFont);
            routeIdLabel->setPos(startPos.x() + 10, startPos.y() - 20);
            routeIdLabel->setData(1, "route");
            routeIdLabel->setZValue(1.7);
        }
    }
    
    qDebug() << "Total routes drawn:" << routesDrawn;
}

void MapView::onHotspotListSelectionChanged() {
    auto selectedItems = ui->hotspotListWidget->selectedItems();
    if (!selectedItems.isEmpty()) {
        int index = ui->hotspotListWidget->row(selectedItems.first());
        auto& hotspots = DataManager::instance().getHotspots();
        if (index >= 0 && index < static_cast<int>(hotspots.size())) {
            updateEssentialsList(hotspots[index].getId());
        }
    }
}

void MapView::updateEssentialsList(int hotspotId) {
    ui->essentialsListWidget->clear();
    
    auto& hotspots = DataManager::instance().getHotspots();
    for (const auto& hotspot : hotspots) {
        if (hotspot.getId() == hotspotId) {
            auto needsList = hotspot.currentNeeds();
            if (needsList.size() > 0) {
                for (size_t i = 0; i < needsList.size(); ++i) {
                    QString item = QString::fromStdString(needsList.get(i));
                    QStringList parts = item.split(',');
                    if (parts.size() >= 2) {
                        ui->essentialsListWidget->addItem("• " + parts[1]);
                    } else {
                        ui->essentialsListWidget->addItem("• " + item);
                    }
                }
            } else {
                // Show default essentials from catalog
                auto& catalog = DataManager::instance().getCatalog();
                for (size_t i = 0; i < catalog.size() && i < 5; ++i) {
                    ui->essentialsListWidget->addItem("• " + QString::fromStdString(catalog[i].getName()));
                }
            }
            break;
        }
    }
}

bool MapView::eventFilter(QObject* obj, QEvent* event) {
    if (obj == ui->mapGraphicsView->viewport() && event->type() == QEvent::MouseButtonPress) {
        QMouseEvent* mouseEvent = static_cast<QMouseEvent*>(event);
        if (mouseEvent->button() == Qt::LeftButton) {
            QPointF scenePos = ui->mapGraphicsView->mapToScene(mouseEvent->pos());
            
            // Check if report form is visible - if so, set coordinates from map click
            if (ui->reportFormWidget->isVisible()) {
                QPointF latLon = scenePosToLatLon(scenePos);
                double lat = latLon.x();
                double lon = latLon.y();
                
                // Fill in the latitude and longitude fields
                ui->reportLatEdit->setText(QString::number(lat, 'f', 6));
                ui->reportLonEdit->setText(QString::number(lon, 'f', 6));
                
                // Show a temporary visual indicator at the clicked location
                // Remove any existing temporary marker
                QList<QGraphicsItem*> items = mapScene_->items();
                for (auto* item : items) {
                    if (item->data(1).toString() == "tempMarker") {
                        mapScene_->removeItem(item);
                        delete item;
                    }
                }
                
                // Add temporary marker at clicked location
                QGraphicsEllipseItem* tempMarker = mapScene_->addEllipse(
                    scenePos.x() - 8, scenePos.y() - 8, 16, 16,
                    QPen(QColor(0, 150, 255), 2),
                    QBrush(QColor(0, 150, 255, 150))
                );
                tempMarker->setData(1, "tempMarker");
                tempMarker->setZValue(10); // Above everything else
                
                return true;
            }
            
            // Otherwise, handle admin route creation
            if (SessionManager::instance().isAdmin()) {
                onMapClicked(scenePos);
                return true;
            }
        }
    }
    return QWidget::eventFilter(obj, event);
}

void MapView::onMapClicked(const QPointF& scenePos) {
    // Only allow route creation for admins
    if (!SessionManager::instance().isAdmin()) {
        return;
    }
    
    // Find hotspot at clicked position
    QGraphicsItem* item = mapScene_->itemAt(scenePos, QTransform());
    if (!item) return;
    
    int hotspotId = item->data(0).toInt();
    if (hotspotId <= 0) return;
    
    // Check if hotspot is already selected
    auto it = std::find(selectedHotspotsForRoute_.begin(), selectedHotspotsForRoute_.end(), hotspotId);
    if (it != selectedHotspotsForRoute_.end()) {
        // Deselect
        selectedHotspotsForRoute_.erase(it);
        // Redraw to remove highlight
        drawHotspots();
    } else {
        // Select for route
        selectedHotspotsForRoute_.push_back(hotspotId);
        // Highlight selected hotspot
        drawHotspots();
    }
    
    // Show route creation dialog if hotspots are selected
    if (selectedHotspotsForRoute_.size() >= 2) {
        bool create = QMessageBox::question(this, "Create Route", 
            QString("You have selected %1 hotspots. Create route now?")
                .arg(selectedHotspotsForRoute_.size()),
            QMessageBox::Yes | QMessageBox::No) == QMessageBox::Yes;
        
        if (create) {
            createRouteFromSelection();
        }
    }
}

void MapView::createRouteFromSelection() {
    if (selectedHotspotsForRoute_.size() < 2) {
        QMessageBox::warning(this, "Insufficient Selection", 
            "Please select at least 2 hotspots to create a route.");
        return;
    }
    
    // Create route plan
    auto& routes = DataManager::instance().getRoutes();
    int routeId = routes.empty() ? 1 : routes.back().getId() + 1;
    RoutePlan route(routeId, "");
    
    auto& hotspots = DataManager::instance().getHotspots();
    int order = 1;
    
    for (int hotspotId : selectedHotspotsForRoute_) {
        for (const auto& hotspot : hotspots) {
            if (hotspot.getId() == hotspotId) {
                Stop stop;
                stop.setHotspotId(hotspotId);
                stop.setOrder(order++);
                stop.setNote("Hotspot: " + hotspot.getTitle());
                route.addStops(stop);
                break;
            }
        }
    }
    
    // Store route
    DataManager::instance().addRoute(route);
    
    QMessageBox::information(this, "Route Created", 
        QString("Route %1 created with %2 stops.").arg(routeId).arg(route.totalStops()));
    
    // Clear selection and redraw
    selectedHotspotsForRoute_.clear();
    refreshHotspots();
}

void MapView::onToggleRouteView(bool checked) {
    routesVisible_ = checked;
    
    // Update button text based on state
    if (ui->toggleRoutesButton) {
        if (SessionManager::instance().isVolunteer()) {
            ui->toggleRoutesButton->setText(checked ? "Hide My Routes" : "Show My Routes");
        } else {
            ui->toggleRoutesButton->setText(checked ? "Hide Routes" : "Show Routes");
        }
    }
    
    drawRoutes();
}
