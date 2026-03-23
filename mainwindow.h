#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "mapview.h"
#include "donationview.h"
#include "historyview.h"
#include "adminpanel.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

signals:
    void logoutRequested();

private slots:
    void onNavigationChanged(int index);
    void onLogoutClicked();

private:
    Ui::MainWindow *ui;
    
    // Views
    MapView *mapView_;
    DonationView *donationView_;
    HistoryView *historyView_;
    AdminPanel *adminPanel_;
    
    void setupViews();
    void updateUserInfo();
    void loadLogo();
};

#endif // MAINWINDOW_H
