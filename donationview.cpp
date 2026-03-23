#include "donationview.h"
#include "ui_donationview.h"
#include "datamanager.h"
#include "sessionmanager.h"
#include "Item.cpp"
#include "paymentdialog.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <map>

DonationView::DonationView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::DonationView)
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
        "    font-size: 11pt; "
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
        "    padding: 10px 20px; "
        "    border: 1px solid #dee2e6; "
        "    border-bottom: none; "
        "    font-weight: 600; "
        "}"
        "QTabBar::tab:selected { "
        "    background-color: #ffffff; "
        "    color: #0d6efd; "
        "    border-bottom: 2px solid #0d6efd; "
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
        "    padding: 12px 8px; "
        "    color: #212529; "
        "}"
        "QTableWidget::item:selected { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "}"
        "QHeaderView::section { "
        "    background-color: #212529; "
        "    color: #ffffff; "
        "    padding: 12px 10px; "
        "    border: 1px solid #495057; "
        "    font-weight: 700; "
        "    font-size: 10pt; "
        "    min-height: 35px; "
        "}"
        "QDoubleSpinBox, QSpinBox { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 4px; "
        "    padding: 6px 30px 6px 6px; "
        "    color: #212529; "
        "    font-size: 11pt; "
        "    min-width: 80px; "
        "}"
        "QDoubleSpinBox:focus, QSpinBox:focus { "
        "    border: 2px solid #0d6efd; "
        "}"
        "QDoubleSpinBox::up-button, QSpinBox::up-button { "
        "    background-color: #e9ecef; "
        "    border: 1px solid #dee2e6; "
        "    border-top-right-radius: 4px; "
        "    width: 20px; "
        "    subcontrol-origin: border; "
        "    subcontrol-position: top right; "
        "}"
        "QDoubleSpinBox::up-button:hover, QSpinBox::up-button:hover { "
        "    background-color: #dee2e6; "
        "}"
        "QDoubleSpinBox::up-arrow, QSpinBox::up-arrow { "
        "    image: none; "
        "    border-left: 4px solid transparent; "
        "    border-right: 4px solid transparent; "
        "    border-bottom: 6px solid #212529; "
        "    width: 0px; "
        "    height: 0px; "
        "}"
        "QDoubleSpinBox::down-button, QSpinBox::down-button { "
        "    background-color: #e9ecef; "
        "    border: 1px solid #dee2e6; "
        "    border-bottom-right-radius: 4px; "
        "    width: 20px; "
        "    subcontrol-origin: border; "
        "    subcontrol-position: bottom right; "
        "}"
        "QDoubleSpinBox::down-button:hover, QSpinBox::down-button:hover { "
        "    background-color: #dee2e6; "
        "}"
        "QDoubleSpinBox::down-arrow, QSpinBox::down-arrow { "
        "    image: none; "
        "    width: 0px; "
        "    height: 0px; "
        "    border-left: 5px solid transparent; "
        "    border-right: 5px solid transparent; "
        "    border-top: 7px solid #212529; "
        "    margin: 2px; "
        "}"
        "QComboBox { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 4px; "
        "    padding: 6px; "
        "    color: #212529; "
        "    font-size: 11pt; "
        "}"
        "QComboBox:focus { "
        "    border: 2px solid #0d6efd; "
        "}"
        "QComboBox QAbstractItemView { "
        "    background-color: #ffffff; "
        "    color: #212529; "
        "    selection-background-color: #0d6efd; "
        "    selection-color: #ffffff; "
        "}"
    );
    
    // Connect monetary donation signals
    connect(ui->monetaryDonateButton, &QPushButton::clicked, this, &DonationView::onMonetaryDonateClicked);
    connect(ui->amountSpinBox, QOverload<double>::of(&QDoubleSpinBox::valueChanged), 
            this, &DonationView::onAmountChanged);
    
    // Connect in-kind donation signals
    connect(ui->addToCartButton, &QPushButton::clicked, this, &DonationView::onAddToCartClicked);
    connect(ui->removeFromCartButton, &QPushButton::clicked, this, &DonationView::onRemoveFromCartClicked);
    connect(ui->checkoutButton, &QPushButton::clicked, this, &DonationView::onCheckoutClicked);
    connect(ui->catalogTable, &QTableWidget::itemSelectionChanged, this, &DonationView::onCatalogItemSelected);
    
    // Setup catalog table
    ui->catalogTable->setColumnCount(4);
    ui->catalogTable->setHorizontalHeaderLabels({"SKU", "Name", "Unit Cost", "Priority"});
    ui->catalogTable->horizontalHeader()->setStretchLastSection(true);
    ui->catalogTable->verticalHeader()->setDefaultSectionSize(40); // Increase row height
    ui->catalogTable->setWordWrap(false);
    ui->catalogTable->setTextElideMode(Qt::ElideNone);
    // Make read-only for non-admins
    if (!SessionManager::instance().isAdmin()) {
        ui->catalogTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    }
    
    // Setup cart table
    ui->cartTable->setColumnCount(3);
    ui->cartTable->setHorizontalHeaderLabels({"Item", "Quantity", "Price"});
    ui->cartTable->horizontalHeader()->setStretchLastSection(true);
    ui->cartTable->verticalHeader()->setDefaultSectionSize(40); // Increase row height
    ui->cartTable->setWordWrap(false);
    ui->cartTable->setTextElideMode(Qt::ElideNone);
    ui->cartTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Always read-only
    
    refreshCatalog();
    refreshCart();
    refreshHotspotComboBox();
}

DonationView::~DonationView()
{
    delete ui;
}

void DonationView::refreshHotspotComboBox() {
    ui->hotspotComboBox->clear();
    ui->inKindHotspotComboBox->clear();
    auto& hotspots = DataManager::instance().getHotspots();
    for (const auto& hotspot : hotspots) {
        QString title = QString::fromStdString(hotspot.getTitle());
        ui->hotspotComboBox->addItem(title);
        ui->inKindHotspotComboBox->addItem(title);
    }
}

void DonationView::refreshCatalog() {
    ui->catalogTable->setRowCount(0);
    
    auto& catalog = DataManager::instance().getCatalog();
    
    for (const auto& item : catalog) {
        int row = ui->catalogTable->rowCount();
        ui->catalogTable->insertRow(row);
        
        QTableWidgetItem* skuItem = new QTableWidgetItem(QString::fromStdString(item.getSku()));
        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(item.getName()));
        QTableWidgetItem* costItem = new QTableWidgetItem(QString("$%1").arg(item.getUnitCost(), 0, 'f', 2));
        QTableWidgetItem* priorityItem = new QTableWidgetItem(QString::number(item.getPriority()));
        
        // Set column widths to ensure full text visibility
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
}

void DonationView::refreshCart() {
    ui->cartTable->setRowCount(0);
    
    const auto& items = cart_.all();
    double total = 0.0;
    
    // Group items by name for display
    std::map<std::string, std::pair<int, int>> itemCounts;
    for (const auto& item : items) {
        std::string name = item.getName();
        itemCounts[name].first += 1;
        itemCounts[name].second = item.getPrice();
    }
    
    for (const auto& [name, countPrice] : itemCounts) {
        int row = ui->cartTable->rowCount();
        ui->cartTable->insertRow(row);
        
        int quantity = countPrice.first;
        int unitPrice = countPrice.second;
        double itemTotal = unitPrice * quantity;
        
        QTableWidgetItem* nameItem = new QTableWidgetItem(QString::fromStdString(name));
        QTableWidgetItem* qtyItem = new QTableWidgetItem(QString::number(quantity));
        QTableWidgetItem* priceItem = new QTableWidgetItem(QString("$%1").arg(itemTotal, 0, 'f', 2));
        
        ui->cartTable->setItem(row, 0, nameItem);
        ui->cartTable->setItem(row, 1, qtyItem);
        ui->cartTable->setItem(row, 2, priceItem);
        
        // Resize columns to content
        ui->cartTable->resizeColumnToContents(0);
        ui->cartTable->resizeColumnToContents(1);
        ui->cartTable->resizeColumnToContents(2);
        
        total += itemTotal;
    }
    
    ui->cartTotalLabel->setText(QString("Total: $%1").arg(total, 0, 'f', 2));
}

void DonationView::updateImpactPreview(double amount) {
    // Calculate impact: $5 feeds 1 person
    int peopleFed = static_cast<int>(amount / 5.0);
    int meals = peopleFed * 3; // 3 meals per person
    
    QString impactText = QString(
        "<b>Impact Preview:</b><br>"
        "Your donation of $%1 will provide:<br>"
        "• %2 meals<br>"
        "• Feeding %3 people for a day"
    ).arg(amount, 0, 'f', 2).arg(meals).arg(peopleFed);
    
    ui->impactLabel->setText(impactText);
}

void DonationView::onAmountChanged() {
    double amount = ui->amountSpinBox->value();
    updateImpactPreview(amount);
}

void DonationView::onMonetaryDonateClicked() {
    double amount = ui->amountSpinBox->value();
    
    if (amount <= 0) {
        QMessageBox::warning(this, "Invalid Amount", "Please enter a donation amount greater than $0.");
        return;
    }
    
    // Show payment dialog
    PaymentDialog paymentDialog(this);
    paymentDialog.setAmount(amount);
    
    if (paymentDialog.exec() != QDialog::Accepted) {
        return; // User cancelled
    }
    
    // Process payment (mock - in real system would use payment processor)
    // The payment dialog has validated the card information
    QString cardNumber = paymentDialog.getCardNumber();
    QString cardHolder = paymentDialog.getCardHolder();
    
    // Build donation using Builder pattern
    Donation::Builder builder;
    Donation donation = builder
        .withId(DataManager::instance().getDonationRepository().getAll().size() + 1)
        .monetary(amount)
        .today()
        .build();
    
    // Process donation through DonationService (Strategy pattern)
    // Use CreditCardProcessor for real payment processing
    bool success = DataManager::instance().getDonationService().process(
        SessionManager::instance().getUsername(),
        donation
    );
    
    if (success) {
        // Save donations immediately
        DataManager::instance().saveDonationsNow();
        
        // Update impact ledger (Observer pattern will notify)
        int impact = donation.computeImpact();
        
        QMessageBox::information(this, "Donation Successful", 
            QString("Thank you for your donation of $%1!\n\n"
                   "Payment processed successfully.\n"
                   "Your contribution will feed %2 people.")
                .arg(amount, 0, 'f', 2)
                .arg(impact));
        
        // Reset form
        ui->amountSpinBox->setValue(0.0);
        updateImpactPreview(0.0);
    } else {
        QMessageBox::critical(this, "Payment Failed", 
            "Payment processing failed. Please try again.");
    }
}

void DonationView::onAddToCartClicked() {
    auto selectedItems = ui->catalogTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select an item from the catalog.");
        return;
    }
    
    int row = selectedItems.first()->row();
    auto& catalog = DataManager::instance().getCatalog();
    
    if (row < static_cast<int>(catalog.size())) {
        const auto& catalogItem = catalog[row];
        int quantity = ui->quantitySpinBox->value();
        
        // Create Item and add to cart
        for (int i = 0; i < quantity; ++i) {
            Item item(catalogItem.getName(), static_cast<int>(catalogItem.getUnitCost()));
            cart_.add(item);
        }
        
        refreshCart();
        
        QMessageBox::information(this, "Added to Cart", 
            QString("Added %1 x %2 to cart.")
                .arg(quantity)
                .arg(QString::fromStdString(catalogItem.getName())));
    }
}

void DonationView::onRemoveFromCartClicked() {
    if (cart_.getNumItems() == 0) {
        QMessageBox::information(this, "Cart Empty", "Your cart is already empty.");
        return;
    }
    
    // Clear entire cart without asking for selection
    clearCart();
    QMessageBox::information(this, "Cart Cleared", "All items have been removed from your cart.");
}

void DonationView::onCheckoutClicked() {
    if (cart_.getNumItems() == 0) {
        QMessageBox::warning(this, "Empty Cart", "Your cart is empty. Please add items before checkout.");
        return;
    }
    
    // Check if hotspot is selected for in-kind donation
    if (ui->inKindHotspotComboBox->currentIndex() < 0) {
        QMessageBox::warning(this, "Hotspot Required", 
            "Please select a hotspot for drop-off before checkout.");
        return;
    }
    
    // Show confirm pledge dialog
    QString hotspotName = ui->inKindHotspotComboBox->currentText();
    double total = static_cast<double>(cart_.total());
    
    auto reply = QMessageBox::question(this, "Confirm Pledge", 
        QString("You are about to pledge the following items for drop-off at:\n\n"
               "Hotspot: %1\n"
               "Total Value: $%2\n\n"
               "Do you want to proceed with payment?")
            .arg(hotspotName)
            .arg(total, 0, 'f', 2),
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply != QMessageBox::Yes) {
        return; // User cancelled
    }
    
    // Show payment dialog for checkout
    PaymentDialog paymentDialog(this);
    paymentDialog.setAmount(total);
    
    if (paymentDialog.exec() != QDialog::Accepted) {
        return; // User cancelled
    }
    
    // Build in-kind donation
    Donation::Builder builder;
    Donation donation = builder
        .withId(DataManager::instance().getDonationRepository().getAll().size() + 1)
        .inKind()
        .today()
        .build();
    
    // Add cart items to donation
    // Group items by catalog item
    std::map<std::string, std::pair<CatalogItem, int>> itemMap;
    const auto& cartItems = cart_.all();
    auto& catalog = DataManager::instance().getCatalog();
    
    for (const auto& cartItem : cartItems) {
        // Find matching catalog item
        for (const auto& catItem : catalog) {
            if (catItem.getName() == cartItem.getName()) {
                itemMap[cartItem.getName()].first = catItem;
                itemMap[cartItem.getName()].second += 1;
                break;
            }
        }
    }
    
    // Add to donation
    for (const auto& [name, itemQty] : itemMap) {
        donation.addLine(itemQty.first, itemQty.second);
    }
    
    // Process donation
    bool success = DataManager::instance().getDonationService().process(
        SessionManager::instance().getUsername(),
        donation
    );
    
    if (success) {
        // Save donations immediately
        DataManager::instance().saveDonationsNow();
        
        QString hotspotName = ui->inKindHotspotComboBox->currentText();
        QMessageBox::information(this, "Donation Successful", 
            QString("Thank you for your in-kind donation!\n\n"
                   "Payment processed successfully.\n"
                   "Total value: $%1\n\n"
                   "Your items will be delivered to:\n%2")
                .arg(total, 0, 'f', 2)
                .arg(hotspotName));
        
        clearCart();
    } else {
        QMessageBox::critical(this, "Checkout Failed", 
            "Checkout processing failed. Please try again.");
    }
}

void DonationView::onCatalogItemSelected() {
    // Enable add to cart button when item is selected
    ui->addToCartButton->setEnabled(!ui->catalogTable->selectedItems().isEmpty());
}

void DonationView::clearCart() {
    // Create new empty cart
    cart_ = Cart();
    refreshCart();
}
