#include "impactdialog.h"
#include "ui_impactdialog.h"

ImpactDialog::ImpactDialog(double totalDonations, int peopleFed, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::ImpactDialog)
{
    ui->setupUi(this);
    setWindowTitle("Donation Impact");
    
    // Set values
    ui->totalDonationsLabel->setText(QString("$%1").arg(totalDonations, 0, 'f', 2));
    ui->peopleFedLabel->setText(QString::number(peopleFed));
    ui->mealsProvidedLabel->setText(QString::number(peopleFed * 3));
    
    // Apply beautiful styling
    setStyleSheet(
        "QDialog { "
        "    background: qlineargradient(x1:0, y1:0, x2:0, y2:1, "
        "        stop:0 #667eea, stop:1 #764ba2); "
        "}"
        "QLabel#titleLabel { "
        "    color: white; "
        "    font-size: 24pt; "
        "    font-weight: bold; "
        "    background: transparent; "
        "}"
        "QLabel#subtitleLabel { "
        "    color: rgba(255, 255, 255, 200); "
        "    font-size: 11pt; "
        "    background: transparent; "
        "}"
        "QWidget#metricsWidget { "
        "    background-color: white; "
        "    border-radius: 12px; "
        "}"
        "QLabel#metricTitleLabel, "
        "QLabel#metricTitleLabel_2, "
        "QLabel#metricTitleLabel_3 { "
        "    color: #2c3e50; "
        "    font-size: 12pt; "
        "    font-weight: bold; "
        "    background: transparent; "
        "}"
        "QLabel#totalDonationsLabel { "
        "    color: #27ae60; "
        "    font-size: 28pt; "
        "    font-weight: bold; "
        "    background: transparent; "
        "}"
        "QLabel#peopleFedLabel { "
        "    color: #3498db; "
        "    font-size: 28pt; "
        "    font-weight: bold; "
        "    background: transparent; "
        "}"
        "QLabel#mealsProvidedLabel { "
        "    color: #e74c3c; "
        "    font-size: 28pt; "
        "    font-weight: bold; "
        "    background: transparent; "
        "}"
        "QLabel#messageLabel { "
        "    color: white; "
        "    font-size: 12pt; "
        "    background: transparent; "
        "    padding: 15px; "
        "}"
        "QPushButton { "
        "    background-color: white; "
        "    color: #667eea; "
        "    border: none; "
        "    padding: 12px 40px; "
        "    border-radius: 6px; "
        "    font-weight: bold; "
        "    font-size: 11pt; "
        "    min-width: 120px; "
        "}"
        "QPushButton:hover { "
        "    background-color: #f0f0f0; "
        "}"
        "QPushButton:pressed { "
        "    background-color: #e0e0e0; "
        "}"
    );
    
    // Set fixed size for better appearance
    resize(550, 500);
    setMinimumSize(550, 500);
}

ImpactDialog::~ImpactDialog()
{
    delete ui;
}

