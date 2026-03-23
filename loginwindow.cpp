#include "loginwindow.h"
#include "ui_loginwindow.h"
#include "datamanager.h"
#include <QMessageBox>
#include <QPixmap>
#include <QIcon>
#include <QFileInfo>
#include <QDir>
#include <QApplication>
#include <QDebug>

LoginWindow::LoginWindow(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::LoginWindow)
{
    ui->setupUi(this);
    
    setWindowTitle("Homeless Help Navigator - Login");
    
    // Apply modern styling with better visibility
    setStyleSheet(
        "QDialog { background-color: #ffffff; }"
        "QLabel { color: #2c3e50; }"
        "QLineEdit { "
        "    padding: 8px; "
        "    border: 2px solid #bdc3c7; "
        "    border-radius: 4px; "
        "    background-color: white; "
        "    font-size: 11pt; "
        "    color: #2c3e50; "
        "}"
        "QLineEdit:focus { "
        "    border: 2px solid #3498db; "
        "}"
        "QComboBox { "
        "    padding: 8px; "
        "    border: 2px solid #bdc3c7; "
        "    border-radius: 4px; "
        "    background-color: white; "
        "    font-size: 11pt; "
        "    color: #2c3e50; "
        "}"
        "QPushButton { "
        "    background-color: #3498db; "
        "    color: white; "
        "    border: none; "
        "    padding: 10px 20px; "
        "    border-radius: 4px; "
        "    font-weight: bold; "
        "    font-size: 11pt; "
        "}"
        "QPushButton:hover { "
        "    background-color: #2980b9; "
        "}"
        "QPushButton:pressed { "
        "    background-color: #21618c; "
        "}"
        "QTabWidget::pane { "
        "    border: 1px solid #bdc3c7; "
        "    border-radius: 4px; "
        "    background-color: #ffffff; "
        "}"
        "QTabBar::tab { "
        "    background-color: #ecf0f1; "
        "    color: #2c3e50; "
        "    padding: 8px 20px; "
        "    border-top-left-radius: 4px; "
        "    border-top-right-radius: 4px; "
        "}"
        "QTabBar::tab:selected { "
        "    background-color: #3498db; "
        "    color: white; "
        "}"
    );
    
    // Connect signals
    connect(ui->loginButton, &QPushButton::clicked, this, &LoginWindow::onLoginClicked);
    connect(ui->signupButton, &QPushButton::clicked, this, &LoginWindow::onSignupClicked);
    connect(ui->visitorButton, &QPushButton::clicked, this, &LoginWindow::onVisitorClicked);
    
    // Set default role (Donor)
    ui->roleComboBox->setCurrentIndex(0);
    
    // Get application directory and current working directory
    QDir appDir = QDir(QApplication::applicationDirPath());
    QDir currentDir = QDir::current();
    
    // Try multiple possible paths for logo
    QStringList possibleLogoPaths = {
        "logo/logo.png",                                    // Relative to current working directory
        currentDir.absoluteFilePath("logo/logo.png"),      // Absolute from current dir
        appDir.absoluteFilePath("logo/logo.png"),            // Relative to app dir
        appDir.absoluteFilePath("../logo/logo.png"),       // One level up from app dir
        appDir.absoluteFilePath("../../logo/logo.png"),    // Two levels up (for build directories)
        "../logo/logo.png",                                 // Relative from current
        "../../logo/logo.png",                              // Two levels up from current
        "../../../logo/logo.png"                           // Three levels up (for nested build dirs)
    };
    
    QString logoPath;
    for (const QString& path : possibleLogoPaths) {
        if (QFileInfo::exists(path)) {
            logoPath = path;
            break;
        }
    }
    
    // Load and display logo
    if (!logoPath.isEmpty()) {
        QPixmap logo(logoPath);
        if (!logo.isNull()) {
            // Scale logo to appropriate size (circular logo, so make it a reasonable size)
            logo = logo.scaled(180, 180, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            ui->logoLabel->setPixmap(logo);
            ui->logoLabel->setAlignment(Qt::AlignCenter);
            ui->logoLabel->setMinimumSize(180, 180);
            ui->logoLabel->setMaximumSize(180, 180);
            qDebug() << "Logo loaded from:" << logoPath;
        } else {
            qDebug() << "Failed to load logo pixmap from:" << logoPath;
        }
    } else {
        qDebug() << "Logo file not found. Tried paths:" << possibleLogoPaths;
    }
    
    // Try multiple possible paths for placeholder
    QStringList possiblePlaceholderPaths = {
        "logo/placeholder.png",
        currentDir.absoluteFilePath("logo/placeholder.png"),
        appDir.absoluteFilePath("logo/placeholder.png"),
        appDir.absoluteFilePath("../logo/placeholder.png"),
        appDir.absoluteFilePath("../../logo/placeholder.png"),
        "../logo/placeholder.png",
        "../../logo/placeholder.png",
        "../../../logo/placeholder.png"
    };
    
    QString placeholderPath;
    for (const QString& path : possiblePlaceholderPaths) {
        if (QFileInfo::exists(path)) {
            placeholderPath = path;
            break;
        }
    }
    
    // Add placeholder icons to username fields
    if (!placeholderPath.isEmpty()) {
        QPixmap placeholderPixmap(placeholderPath);
        if (!placeholderPixmap.isNull()) {
            // Scale placeholder to icon size (24x24 for better visibility in input field)
            placeholderPixmap = placeholderPixmap.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            QIcon placeholderIcon(placeholderPixmap);
            
            // Add icon to login username field
            ui->loginUsernameEdit->addAction(placeholderIcon, QLineEdit::LeadingPosition);
            // Add icon to signup username field
            ui->signupUsernameEdit->addAction(placeholderIcon, QLineEdit::LeadingPosition);
            
            qDebug() << "Placeholder icon loaded successfully from:" << placeholderPath;
        } else {
            qDebug() << "Failed to load placeholder pixmap from:" << placeholderPath;
        }
    } else {
        qDebug() << "Placeholder file not found. Current dir:" << currentDir.absolutePath();
        qDebug() << "Tried paths:" << possiblePlaceholderPaths;
    }
    
    // Set focus to login username field
    ui->loginUsernameEdit->setFocus();
}

LoginWindow::~LoginWindow()
{
    delete ui;
}

bool LoginWindow::validateInput() {
    // Check if we're on login or signup tab
    bool isLoginTab = (ui->tabWidget->currentIndex() == 0);
    
    if (isLoginTab) {
        if (ui->loginUsernameEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please enter a username.");
            return false;
        }
        if (ui->loginPasswordEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please enter a password.");
            return false;
        }
    } else {
        if (ui->signupUsernameEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please enter a username.");
            return false;
        }
        if (ui->signupPasswordEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Input Error", "Please enter a password.");
            return false;
        }
    }
    
    return true;
}

SessionManager::UserRole LoginWindow::getRoleFromComboBox() {
    QString roleText = ui->roleComboBox->currentText();
    
    // Admin is not available in signup, only Donor and Volunteer
    if (roleText == "Volunteer") {
        return SessionManager::UserRole::Volunteer;
    } else {
        return SessionManager::UserRole::Donor;
    }
}

void LoginWindow::onLoginClicked() {
    if (!validateInput()) {
        return;
    }
    
    QString username = ui->loginUsernameEdit->text();
    QString password = ui->loginPasswordEdit->text();
    
    // Authenticate with DataManager
    std::string role;
    bool authenticated = DataManager::instance().authenticateUser(
        username.toStdString(),
        password.toStdString(),
        role
    );
    
    if (authenticated) {
        // Determine role
        SessionManager::UserRole userRole = SessionManager::UserRole::Donor;
        if (role == "admin") {
            userRole = SessionManager::UserRole::Admin;
        } else if (role == "volunteer") {
            userRole = SessionManager::UserRole::Volunteer;
        }
        
        // Login to session
        SessionManager::instance().login(username.toStdString(), userRole);
        
        // Accept dialog
        accept();
    } else {
        QMessageBox::warning(this, "Login Failed", 
            "Invalid username or password. Please try again.");
    }
}

void LoginWindow::onSignupClicked() {
    if (!validateInput()) {
        return;
    }
    
    QString username = ui->signupUsernameEdit->text();
    QString password = ui->signupPasswordEdit->text();
    SessionManager::UserRole role = getRoleFromComboBox();
    
    // Convert role to string (Admin is not available in signup)
    std::string roleStr = "donor";
    if (role == SessionManager::UserRole::Volunteer) {
        roleStr = "volunteer";
    }
    // Note: Admin role cannot be created through signup
    
    // Register with SignUp service
    bool success = DataManager::instance().getSignUp().signupRegister(
        username.toStdString(),
        password.toStdString(),
        roleStr
    );
    
    if (success) {
        // Save users to persist the new account
        DataManager::instance().saveUsers();
        
        QMessageBox::information(this, "Success", 
            "Account created successfully! Please switch to the Login tab to sign in.");
        
        // Clear password field
        ui->signupPasswordEdit->clear();
        // Switch to login tab
        ui->tabWidget->setCurrentIndex(0);
        // Pre-fill username in login tab
        ui->loginUsernameEdit->setText(username);
    } else {
        QMessageBox::warning(this, "Signup Failed", 
            "Username already exists. Please choose a different username.");
    }
}

void LoginWindow::onVisitorClicked() {
    // Login as visitor (no authentication required)
    SessionManager::instance().login("visitor", SessionManager::UserRole::None);
    accept();
}

