#ifndef LOGINWINDOW_H
#define LOGINWINDOW_H

#include <QDialog>
#include "sessionmanager.h"

namespace Ui {
class LoginWindow;
}

class LoginWindow : public QDialog
{
    Q_OBJECT

public:
    explicit LoginWindow(QWidget *parent = nullptr);
    ~LoginWindow();

private slots:
    void onLoginClicked();
    void onSignupClicked();
    void onVisitorClicked();

private:
    Ui::LoginWindow *ui;
    
    bool validateInput();
    SessionManager::UserRole getRoleFromComboBox();
};

#endif // LOGINWINDOW_H
