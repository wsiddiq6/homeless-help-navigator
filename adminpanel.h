#ifndef ADMINPANEL_H
#define ADMINPANEL_H

#include <QWidget>

namespace Ui {
class AdminPanel;
}

class AdminPanel : public QWidget
{
    Q_OBJECT

public:
    explicit AdminPanel(QWidget *parent = nullptr);
    ~AdminPanel();

    void refreshData();
    void refreshRoutes();

private slots:
    void onVerifyHotspotClicked();
    void onRejectHotspotClicked();
    void onPlanRouteClicked();
    void onAddCatalogItemClicked();
    void onImportDataClicked();
    void onExportDataClicked();
    void onAssignVolunteerClicked();
    void onResetDataClicked();

private:
    Ui::AdminPanel *ui;
};

#endif // ADMINPANEL_H
