#ifndef IMPACTDIALOG_H
#define IMPACTDIALOG_H

#include <QDialog>

namespace Ui {
class ImpactDialog;
}

class ImpactDialog : public QDialog
{
    Q_OBJECT

public:
    explicit ImpactDialog(double totalDonations, int peopleFed, QWidget *parent = nullptr);
    ~ImpactDialog();

private:
    Ui::ImpactDialog *ui;
};

#endif // IMPACTDIALOG_H

