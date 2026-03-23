#ifndef PAYMENTDIALOG_H
#define PAYMENTDIALOG_H

#include <QDialog>
#include <QString>

namespace Ui {
class PaymentDialog;
}

class PaymentDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PaymentDialog(QWidget *parent = nullptr);
    ~PaymentDialog();

    // Get payment information
    QString getCardNumber() const;
    QString getCardHolder() const;
    QString getExpiryDate() const;
    QString getCVV() const;
    double getAmount() const;

    void setAmount(double amount);

private slots:
    void onPayClicked();
    void onCancelClicked();
    void validateInput();

private:
    Ui::PaymentDialog *ui;
    bool validateCardNumber(const QString& cardNumber);
    bool validateExpiryDate(const QString& expiry);
    bool validateCVV(const QString& cvv);
};

#endif // PAYMENTDIALOG_H

