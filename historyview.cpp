#include "historyview.h"
#include "ui_historyview.h"
#include "datamanager.h"
#include "sessionmanager.h"
#include "ImportExportService.h"
#include "ReceiptWriter.h"
#include "DonationKind.h"
#include <QMessageBox>
#include <QTableWidgetItem>
#include <QFileDialog>
#include <fstream>
#include <unordered_map>
#include <map>

HistoryView::HistoryView(QWidget *parent)
    : QWidget(parent)
    , ui(new Ui::HistoryView)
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
        "    font-size: 11pt; "
        "    background-color: transparent; "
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
    
    // Setup table
    ui->historyTable->setColumnCount(5);
    ui->historyTable->setHorizontalHeaderLabels({"ID", "Date", "Type", "Amount", "Impact (People Fed)"});
    ui->historyTable->horizontalHeader()->setStretchLastSection(true);
    ui->historyTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->historyTable->verticalHeader()->setDefaultSectionSize(40); // Increase row height
    ui->historyTable->setWordWrap(false);
    ui->historyTable->setTextElideMode(Qt::ElideNone);
    ui->historyTable->setEditTriggers(QAbstractItemView::NoEditTriggers); // Read-only
    
    // Connect signals
    connect(ui->viewReceiptButton, &QPushButton::clicked, this, &HistoryView::onViewReceiptClicked);
    connect(ui->exportButton, &QPushButton::clicked, this, &HistoryView::onExportClicked);
    
    refreshHistory();
}

HistoryView::~HistoryView()
{
    delete ui;
}

void HistoryView::refreshHistory() {
    ui->historyTable->setRowCount(0);
    
    bool isAdmin = SessionManager::instance().isAdmin();
    std::string username = SessionManager::instance().getUsername();
    
    // For admins, show all donations; for others, show only their own
    std::vector<Donation> donations;
    if (isAdmin) {
        donations = DataManager::instance().getDonationRepository().getAll();
        // Update table headers for admin view
        ui->historyTable->setColumnCount(6);
        ui->historyTable->setHorizontalHeaderLabels({"ID", "Date", "Donor", "Type", "Amount", "Impact (People Fed)"});
    } else {
        donations = DataManager::instance().getDonationRepository().getDonationsByUser(username);
        ui->historyTable->setColumnCount(5);
        ui->historyTable->setHorizontalHeaderLabels({"ID", "Date", "Type", "Amount", "Impact (People Fed)"});
    }
    
    // Get totals
    double total = 0.0;
    int totalPeopleFed = 0;
    
    for (const auto& donation : donations) {
        int row = ui->historyTable->rowCount();
        ui->historyTable->insertRow(row);
        
        QString type = (donation.getKind() == DonationKind::Monetary) ? "Monetary" : "In-Kind";
        
        QTableWidgetItem* idItem = new QTableWidgetItem(QString::number(donation.getId()));
        QTableWidgetItem* dateItem = new QTableWidgetItem(QString::fromStdString(donation.getDate()));
        
        int col = 2;
        if (isAdmin) {
            // Add donor column for admin
            std::string donor = DataManager::instance().getDonationRepository().getDonorUsername(donation.getId());
            QTableWidgetItem* donorItem = new QTableWidgetItem(QString::fromStdString(donor));
            ui->historyTable->setItem(row, col++, donorItem);
        }
        
        QTableWidgetItem* typeItem = new QTableWidgetItem(type);
        QTableWidgetItem* amountItem = new QTableWidgetItem(QString("$%1").arg(donation.totalValue(), 0, 'f', 2));
        QTableWidgetItem* impactItem = new QTableWidgetItem(QString::number(donation.computeImpact()));
        
        ui->historyTable->setItem(row, 0, idItem);
        ui->historyTable->setItem(row, 1, dateItem);
        ui->historyTable->setItem(row, col++, typeItem);
        ui->historyTable->setItem(row, col++, amountItem);
        ui->historyTable->setItem(row, col++, impactItem);
        
        // Resize columns to content
        for (int c = 0; c < ui->historyTable->columnCount(); ++c) {
            ui->historyTable->resizeColumnToContents(c);
        }
        
        total += donation.totalValue();
        totalPeopleFed += donation.computeImpact();
    }
    
    // Update summary
    QString title = isAdmin ? "All Donations Impact" : "Your Donation Impact";
    QString impactVisualization = generateImpactVisualization(total, totalPeopleFed);
    
    ui->summaryLabel->setText(QString(
        "<html><body>"
        "<h3 style='color:#2c3e50;'>%1</h3>"
        "<p><b>Total Donations:</b> <span style='color:#27ae60; font-size:14pt;'>$%2</span></p>"
        "<p><b>People Fed:</b> <span style='color:#3498db; font-size:14pt;'>%3</span></p>"
        "<hr>"
        "%4"
        "</body></html>"
    ).arg(title).arg(total, 0, 'f', 2).arg(totalPeopleFed).arg(impactVisualization));
}

void HistoryView::onViewReceiptClicked() {
    auto selectedItems = ui->historyTable->selectedItems();
    
    if (selectedItems.isEmpty()) {
        QMessageBox::warning(this, "No Selection", "Please select a donation to view its receipt.");
        return;
    }
    
    int row = selectedItems.first()->row();
    QString donationId = ui->historyTable->item(row, 0)->text();
    
    // Get the actual donation
    bool isAdmin = SessionManager::instance().isAdmin();
    int id = donationId.toInt();
    const Donation* donation = nullptr;
    std::string donorUsername;
    
    if (isAdmin) {
        // For admin, search all donations
        auto allDonations = DataManager::instance().getDonationRepository().getAll();
        for (const auto& d : allDonations) {
            if (d.getId() == id) {
                donation = &d;
                donorUsername = DataManager::instance().getDonationRepository().getDonorUsername(id);
                break;
            }
        }
    } else {
        // For regular users, search their own donations
        std::string username = SessionManager::instance().getUsername();
        auto userDonations = DataManager::instance().getDonationRepository().getDonationsByUser(username);
        for (const auto& d : userDonations) {
            if (d.getId() == id) {
                donation = &d;
                donorUsername = username;
                break;
            }
        }
    }
    
    if (!donation) {
        QMessageBox::warning(this, "Error", "Could not find donation details.");
        return;
    }
    
    // Generate receipt using ReceiptWriter
    ReceiptWriter writer;
    int impact = donation->computeImpact();
    Receipt receipt = writer.save(*donation, impact);
    
    QString date = QString::fromStdString(donation->getDate());
    QString type = (donation->getKind() == DonationKind::Monetary) ? "Monetary" : "In-Kind";
    QString amount = QString("$%1").arg(donation->totalValue(), 0, 'f', 2);
    
    QString receiptText = QString(
        "DONATION RECEIPT\n"
        "================\n\n"
        "Receipt Code: %1\n"
        "Date: %2\n"
        "Donor: %3\n\n"
        "Donation Type: %4\n"
        "Amount: %5\n"
        "Impact: %6 people fed\n\n"
        "Thank you for your generosity!\n"
        "Homeless Help Navigator\n\n"
        "Receipt Link: %7"
    ).arg(QString::fromStdString(receipt.getCode()))
     .arg(date)
     .arg(QString::fromStdString(donorUsername))
     .arg(type)
     .arg(amount)
     .arg(impact)
     .arg(QString::fromStdString(receipt.getPdfLink()));
    
    QMessageBox::information(this, "Donation Receipt", receiptText);
}

void HistoryView::onExportClicked() {
    bool isAdmin = SessionManager::instance().isAdmin();
    QString defaultName = isAdmin ? "all_donations_export.csv" : "donation_history.csv";
    QString filename = QFileDialog::getSaveFileName(this, "Export Donation History", 
        defaultName, "CSV Files (*.csv)");
    
    if (filename.isEmpty()) {
        return;
    }
    
    std::ofstream file(filename.toStdString());
    
    if (!file.is_open()) {
        QMessageBox::critical(this, "Export Failed", "Could not create export file.");
        return;
    }
    
    // Get donations
    std::vector<Donation> donations;
    if (isAdmin) {
        donations = DataManager::instance().getDonationRepository().getAll();
        file << "ID,Date,Donor,Type,Amount,Impact\n";
    } else {
        std::string username = SessionManager::instance().getUsername();
        donations = DataManager::instance().getDonationRepository().getDonationsByUser(username);
        file << "ID,Date,Type,Amount,Impact\n";
    }
    
    // Write data
    for (const auto& donation : donations) {
        QString type = (donation.getKind() == DonationKind::Monetary) ? "Monetary" : "In-Kind";
        file << donation.getId() << ","
             << donation.getDate() << ",";
        if (isAdmin) {
            std::string donor = DataManager::instance().getDonationRepository().getDonorUsername(donation.getId());
            file << donor << ",";
        }
        file << type.toStdString() << ","
             << donation.totalValue() << ","
             << donation.computeImpact() << "\n";
    }
    
    file.close();
    
    QMessageBox::information(this, "Export Successful", 
        QString("Donation history exported to:\n%1\n\nTotal records: %2").arg(filename).arg(donations.size()));
}

QString HistoryView::generateImpactVisualization(double total, int peopleFed) {
    // Create a simple text-based visualization
    int meals = peopleFed * 3; // 3 meals per person per day
    int daysFed = peopleFed; // Assuming 1 day per person
    
    QString visualization = QString(
        "<div style='background-color:#ecf0f1; padding:10px; border-radius:5px; margin-top:10px;'>"
        "<h4 style='color:#2c3e50; margin-top:0;'>Impact Breakdown</h4>"
        "<table style='width:100%%;'>"
        "<tr><td><b>Meals Provided:</b></td><td style='color:#e74c3c; font-size:12pt;'>%1</td></tr>"
        "<tr><td><b>Days of Support:</b></td><td style='color:#9b59b6; font-size:12pt;'>%2</td></tr>"
        "<tr><td><b>Average per Person:</b></td><td style='color:#16a085; font-size:12pt;'>$%3</td></tr>"
        "</table>"
        "<p style='margin-top:10px; color:#7f8c8d; font-style:italic;'>"
        "Your generosity is making a real difference in people's lives!</p>"
        "</div>"
    ).arg(meals).arg(daysFed).arg(peopleFed > 0 ? (total / peopleFed) : 0.0, 0, 'f', 2);
    
    return visualization;
}
