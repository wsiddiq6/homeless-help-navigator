#include "paymentdialog.h"
#include "ui_paymentdialog.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QDate>

PaymentDialog::PaymentDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PaymentDialog)
{
    ui->setupUi(this);
    setWindowTitle("Payment Information");
    
    // Apply beautiful styling with excellent contrast
    setStyleSheet(
        "QDialog { "
        "    background-color: #ffffff; "
        "}"
        "QLabel { "
        "    color: #212529; "
        "    background-color: transparent; "
        "}"
        "QLabel#titleLabel { "
        "    color: #212529; "
        "    font-size: 18pt; "
        "    font-weight: 700; "
        "}"
        "QLabel#amountLabel { "
        "    color: #0d6efd; "
        "    font-size: 20pt; "
        "    font-weight: 700; "
        "}"
        "QLineEdit { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 6px; "
        "    padding: 10px; "
        "    color: #212529; "
        "    font-size: 11pt; "
        "}"
        "QLineEdit:focus { "
        "    border: 2px solid #0d6efd; "
        "    background-color: #f8f9fa; "
        "}"
        "QPushButton { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "    border: none; "
        "    padding: 12px 30px; "
        "    border-radius: 6px; "
        "    font-weight: 600; "
        "    font-size: 11pt; "
        "    min-width: 100px; "
        "}"
        "QPushButton:hover { "
        "    background-color: #0b5ed7; "
        "}"
        "QPushButton:pressed { "
        "    background-color: #0a58ca; "
        "}"
        "QPushButton:disabled { "
        "    background-color: #6c757d; "
        "    color: #ffffff; "
        "}"
    );
    
    // Set amount to 0 by default
    ui->amountLabel->setText("$0.00");
    
    // Add validators
    // Card number: 16 digits, spaces allowed
    QRegularExpression cardRegex("^[0-9 ]{13,19}$");
    ui->cardNumberEdit->setValidator(new QRegularExpressionValidator(cardRegex, this));
    
    // Expiry: MM/YY format
    QRegularExpression expiryRegex("^(0[1-9]|1[0-2])/[0-9]{2}$");
    ui->expiryEdit->setValidator(new QRegularExpressionValidator(expiryRegex, this));
    ui->expiryEdit->setPlaceholderText("MM/YY");
    
    // CVV: 3-4 digits
    QRegularExpression cvvRegex("^[0-9]{3,4}$");
    ui->cvvEdit->setValidator(new QRegularExpressionValidator(cvvRegex, this));
    ui->cvvEdit->setEchoMode(QLineEdit::Password);
    ui->cvvEdit->setMaxLength(4);
    
    // Connect signals
    connect(ui->payButton, &QPushButton::clicked, this, &PaymentDialog::onPayClicked);
    connect(ui->cancelButton, &QPushButton::clicked, this, &PaymentDialog::onCancelClicked);
    
    // Real-time validation
    connect(ui->cardNumberEdit, &QLineEdit::textChanged, this, &PaymentDialog::validateInput);
    connect(ui->expiryEdit, &QLineEdit::textChanged, this, &PaymentDialog::validateInput);
    connect(ui->cvvEdit, &QLineEdit::textChanged, this, &PaymentDialog::validateInput);
    connect(ui->cardHolderEdit, &QLineEdit::textChanged, this, &PaymentDialog::validateInput);
}

PaymentDialog::~PaymentDialog()
{
    delete ui;
}

void PaymentDialog::setAmount(double amount)
{
    ui->amountLabel->setText(QString("$%1").arg(amount, 0, 'f', 2));
}

QString PaymentDialog::getCardNumber() const
{
    return ui->cardNumberEdit->text().remove(' ');
}

QString PaymentDialog::getCardHolder() const
{
    return ui->cardHolderEdit->text();
}

QString PaymentDialog::getExpiryDate() const
{
    return ui->expiryEdit->text();
}

QString PaymentDialog::getCVV() const
{
    return ui->cvvEdit->text();
}

double PaymentDialog::getAmount() const
{
    QString amountText = ui->amountLabel->text();
    amountText.remove('$');
    return amountText.toDouble();
}

bool PaymentDialog::validateCardNumber(const QString& cardNumber)
{
    QString cleaned = cardNumber;
    cleaned.remove(' '); // Remove spaces
    // Luhn algorithm check
    if (cleaned.length() < 13 || cleaned.length() > 19) return false;
    
    int sum = 0;
    bool alternate = false;
    for (int i = cleaned.length() - 1; i >= 0; i--) {
        int n = cleaned[i].digitValue();
        if (alternate) {
            n *= 2;
            if (n > 9) n -= 9;
        }
        sum += n;
        alternate = !alternate;
    }
    return (sum % 10) == 0;
}

bool PaymentDialog::validateExpiryDate(const QString& expiry)
{
    if (expiry.length() != 5) return false;
    QStringList parts = expiry.split('/');
    if (parts.size() != 2) return false;
    
    int month = parts[0].toInt();
    int year = parts[1].toInt();
    
    if (month < 1 || month > 12) return false;
    
    // Check if not expired (simplified - assumes current year is 2024-2025 range)
    QDate currentDate = QDate::currentDate();
    int currentYear = currentDate.year() % 100;
    int currentMonth = currentDate.month();
    
    if (year < currentYear) return false;
    if (year == currentYear && month < currentMonth) return false;
    
    return true;
}

bool PaymentDialog::validateCVV(const QString& cvv)
{
    return cvv.length() >= 3 && cvv.length() <= 4;
}

void PaymentDialog::validateInput()
{
    bool valid = true;
    
    if (ui->cardNumberEdit->text().remove(' ').length() < 13) {
        valid = false;
    }
    
    if (ui->cardHolderEdit->text().trimmed().isEmpty()) {
        valid = false;
    }
    
    if (ui->expiryEdit->text().length() != 5) {
        valid = false;
    }
    
    if (ui->cvvEdit->text().length() < 3) {
        valid = false;
    }
    
    ui->payButton->setEnabled(valid);
}

void PaymentDialog::onPayClicked()
{
    // Validate all fields
    if (ui->cardNumberEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter a card number.");
        return;
    }
    
    if (!validateCardNumber(ui->cardNumberEdit->text())) {
        QMessageBox::warning(this, "Validation Error", "Invalid card number. Please check and try again.");
        return;
    }
    
    if (ui->cardHolderEdit->text().trimmed().isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter the cardholder name.");
        return;
    }
    
    if (ui->expiryEdit->text().length() != 5) {
        QMessageBox::warning(this, "Validation Error", "Please enter expiry date in MM/YY format.");
        return;
    }
    
    if (!validateExpiryDate(ui->expiryEdit->text())) {
        QMessageBox::warning(this, "Validation Error", "Invalid or expired card. Please check the expiry date.");
        return;
    }
    
    if (ui->cvvEdit->text().length() < 3) {
        QMessageBox::warning(this, "Validation Error", "Please enter a valid CVV.");
        return;
    }
    
    // All validations passed
    accept();
}

void PaymentDialog::onCancelClicked()
{
    reject();
}

