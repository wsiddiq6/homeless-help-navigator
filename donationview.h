#ifndef DONATIONVIEW_H
#define DONATIONVIEW_H

#include <QWidget>
#include "Cart.h"
#include "Donation.h"

namespace Ui {
class DonationView;
}

class DonationView : public QWidget
{
    Q_OBJECT

public:
    explicit DonationView(QWidget *parent = nullptr);
    ~DonationView();

    void refreshCatalog();
    void refreshCart();
    void refreshHotspotComboBox();

private slots:
    // Monetary donation
    void onMonetaryDonateClicked();
    void onAmountChanged();
    
    // In-kind donation
    void onAddToCartClicked();
    void onRemoveFromCartClicked();
    void onCheckoutClicked();
    
    // Catalog
    void onCatalogItemSelected();

private:
    Ui::DonationView *ui;
    Cart cart_;
    
    void updateImpactPreview(double amount);
    void clearCart();
};

#endif // DONATIONVIEW_H
