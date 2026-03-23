#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include "sessionmanager.h"
#include <QMessageBox>
#include <QPixmap>
#include <QImage>
#include <QImageReader>
#include <QFileInfo>
#include <QDir>
#include <QApplication>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    
    setWindowTitle("Homeless Help Navigator");
    
    // Apply modern styling with excellent readability and contrast
    setStyleSheet(
        "QMainWindow { "
        "    background-color: #f8f9fa; "
        "}"
        "QWidget { "
        "    color: #212529; "
        "    background-color: #ffffff; "
        "}"
        "QLabel { "
        "    color: #212529; "
        "    background-color: transparent; "
        "}"
        "QListWidget { "
        "    background-color: #ffffff; "
        "    border: 2px solid #dee2e6; "
        "    border-radius: 6px; "
        "    padding: 8px; "
        "    font-size: 12pt; "
        "    color: #212529; "
        "    selection-background-color: #0d6efd; "
        "    selection-color: #ffffff; "
        "}"
        "QListWidget::item { "
        "    padding: 12px; "
        "    border-radius: 4px; "
        "    color: #212529; "
        "    min-height: 20px; "
        "}"
        "QListWidget::item:selected { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "}"
        "QListWidget::item:hover:!selected { "
        "    background-color: #e9ecef; "
        "    color: #212529; "
        "}"
        "QPushButton { "
        "    background-color: #0d6efd; "
        "    color: #ffffff; "
        "    border: none; "
        "    padding: 12px 20px; "
        "    border-radius: 6px; "
        "    font-weight: 600; "
        "    font-size: 11pt; "
        "    min-height: 20px; "
        "}"
        "QPushButton:hover { "
        "    background-color: #0b5ed7; "
        "}"
        "QPushButton:pressed { "
        "    background-color: #0a58ca; "
        "}"
        "QWidget#userInfoWidget { "
        "    background-color: #e9ecef; "
        "    padding: 12px; "
        "    border-radius: 6px; "
        "    border: 1px solid #dee2e6; "
        "}"
        "QLabel#userInfoLabel { "
        "    background-color: transparent; "
        "    color: #212529; "
        "    font-weight: 600; "
        "    font-size: 11pt; "
        "}"
        "QLabel#userIconLabel { "
        "    background-color: transparent; "
        "}"
        "QLabel#appTitleLabel { "
        "    color: #212529; "
        "    font-weight: 700; "
        "    font-size: 16pt; "
        "    padding: 10px; "
        "}"
    );
    
    // Create views
    mapView_ = new MapView(this);
    donationView_ = new DonationView(this);
    historyView_ = new HistoryView(this);
    adminPanel_ = new AdminPanel(this);
    
    setupViews();
    updateUserInfo();
    loadLogo();
    
    // Connect navigation
    connect(ui->navigationList, &QListWidget::currentRowChanged, this, &MainWindow::onNavigationChanged);
    connect(ui->logoutButton, &QPushButton::clicked, this, &MainWindow::onLogoutClicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::setupViews() {
    // Add views to stacked widget
    ui->stackedWidget->addWidget(mapView_);
    ui->stackedWidget->addWidget(donationView_);
    ui->stackedWidget->addWidget(historyView_);
    ui->stackedWidget->addWidget(adminPanel_);
    
    // Setup navigation list
    ui->navigationList->addItem("Map View");
    
    // Donate and History only for logged-in users (not visitors)
    std::string username = SessionManager::instance().getUsername();
    bool isVisitor = (username == "visitor");
    
    if (!isVisitor) {
        ui->navigationList->addItem("Donate");
        ui->navigationList->addItem("History");
    }
    
    // Add admin panel only for admins
    if (SessionManager::instance().isAdmin()) {
        ui->navigationList->addItem("Admin Panel");
    }
    
    // Set default view
    ui->navigationList->setCurrentRow(0);
    ui->stackedWidget->setCurrentIndex(0);
}

void MainWindow::loadLogo() {
    // Get application directory and current working directory
    QDir appDir = QDir(QApplication::applicationDirPath());
    QDir currentDir = QDir::current();
    
    // Try multiple possible paths for logo
    QStringList possibleLogoPaths = {
        "logo/logo.png",
        currentDir.absoluteFilePath("logo/logo.png"),
        appDir.absoluteFilePath("logo/logo.png"),
        appDir.absoluteFilePath("../logo/logo.png"),
        appDir.absoluteFilePath("../../logo/logo.png"),
        "../logo/logo.png",
        "../../logo/logo.png",
        "../../../logo/logo.png"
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
            // Scale logo to appropriate size (120x120 for sidebar)
            logo = logo.scaled(120, 120, Qt::KeepAspectRatio, Qt::SmoothTransformation);
            ui->logoLabel->setPixmap(logo);
            ui->logoLabel->setAlignment(Qt::AlignCenter);
            ui->logoLabel->setScaledContents(true);
            ui->logoLabel->show();
            qDebug() << "Logo loaded successfully from:" << logoPath;
        } else {
            qDebug() << "Failed to load logo pixmap from:" << logoPath;
        }
    } else {
        qDebug() << "Logo file not found. Current dir:" << currentDir.absolutePath();
        qDebug() << "App dir:" << appDir.absolutePath();
        qDebug() << "Tried paths:" << possibleLogoPaths;
    }
}

void MainWindow::updateUserInfo() {
    QString username = QString::fromStdString(SessionManager::instance().getUsername());
    QString role;
    
    if (SessionManager::instance().isAdmin()) {
        role = "Administrator";
    } else if (SessionManager::instance().isVolunteer()) {
        role = "Volunteer";
    } else {
        role = "Donor";
    }
    
    // Try to load placeholder icon
    QDir appDir = QDir(QApplication::applicationDirPath());
    QDir currentDir = QDir::current();
    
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
        QFileInfo fileInfo(path);
        if (fileInfo.exists() && fileInfo.isFile()) {
            placeholderPath = path;
            qDebug() << "Found placeholder at:" << path;
            break;
        }
    }
    
    // Set placeholder icon if available
    if (!placeholderPath.isEmpty()) {
        QFileInfo fileInfo(placeholderPath);
        if (fileInfo.exists() && fileInfo.isFile()) {
            qDebug() << "Placeholder file exists:" << placeholderPath;
            qDebug() << "File size:" << fileInfo.size() << "bytes";
            
            // Try loading with QImage first (more robust)
            QImage placeholderImage(placeholderPath);
            if (!placeholderImage.isNull()) {
                // Convert QImage to QPixmap
                QPixmap placeholderPixmap = QPixmap::fromImage(placeholderImage);
                if (!placeholderPixmap.isNull()) {
                    // Scale placeholder to appropriate size (40x40 for user info)
                    placeholderPixmap = placeholderPixmap.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    ui->userIconLabel->setPixmap(placeholderPixmap);
                    ui->userIconLabel->show();
                    qDebug() << "User icon loaded successfully from:" << placeholderPath;
                } else {
                    qDebug() << "Failed to convert QImage to QPixmap from:" << placeholderPath;
                    ui->userIconLabel->hide();
                }
            } else {
                // Try direct QPixmap load as fallback
                QPixmap placeholderPixmap(placeholderPath);
                if (!placeholderPixmap.isNull()) {
                    placeholderPixmap = placeholderPixmap.scaled(40, 40, Qt::KeepAspectRatio, Qt::SmoothTransformation);
                    ui->userIconLabel->setPixmap(placeholderPixmap);
                    ui->userIconLabel->show();
                    qDebug() << "User icon loaded successfully (direct QPixmap) from:" << placeholderPath;
                } else {
                    qDebug() << "Failed to load placeholder image. File format may not be supported.";
                    qDebug() << "Supported formats:" << QImageReader::supportedImageFormats();
                    ui->userIconLabel->hide();
                }
            }
        } else {
            qDebug() << "Placeholder file does not exist or is not a file:" << placeholderPath;
            ui->userIconLabel->hide();
        }
    } else {
        ui->userIconLabel->hide();
        qDebug() << "Placeholder file not found for user icon.";
        qDebug() << "Current dir:" << currentDir.absolutePath();
        qDebug() << "App dir:" << appDir.absolutePath();
        qDebug() << "Tried paths:" << possiblePlaceholderPaths;
    }
    
    // Set user info text
    ui->userInfoLabel->setText(QString("<b>User:</b> %1<br><b>(%2)</b>").arg(username).arg(role));
}

void MainWindow::onNavigationChanged(int index) {
    // Map navigation index to view index
    std::string username = SessionManager::instance().getUsername();
    bool isVisitor = (username == "visitor");
    
    // Calculate actual view index based on available views
    int viewIndex = index;
    if (isVisitor && index >= 1) {
        // Visitor only has Map View, so all other indices map to 0
        viewIndex = 0;
    } else if (!isVisitor && SessionManager::instance().isAdmin()) {
        // Admin has all views: Map(0), Donate(1), History(2), Admin(3)
        viewIndex = index;
    } else if (!isVisitor) {
        // Regular user: Map(0), Donate(1), History(2)
        viewIndex = index;
    }
    
    if (viewIndex >= 0 && viewIndex < ui->stackedWidget->count()) {
        ui->stackedWidget->setCurrentIndex(viewIndex);
        
        // Refresh view data when switching
        switch (viewIndex) {
            case 0: // Map
                mapView_->refreshHotspots();
                // Routes are drawn automatically in refreshHotspots
                break;
            case 1: // Donate
                if (!isVisitor) {
                    donationView_->refreshCatalog();
                    donationView_->refreshHotspotComboBox();
                }
                break;
            case 2: // History
                if (!isVisitor) {
                    historyView_->refreshHistory();
                }
                break;
            case 3: // Admin
                if (SessionManager::instance().isAdmin()) {
                    adminPanel_->refreshData();
                }
                break;
        }
    }
}

void MainWindow::onLogoutClicked() {
    auto reply = QMessageBox::question(this, "Logout", 
        "Are you sure you want to logout?",
        QMessageBox::Yes | QMessageBox::No);
    
    if (reply == QMessageBox::Yes) {
        SessionManager::instance().logout();
        // Don't close - let main.cpp handle showing login window again
        hide();
        // Emit signal to main to show login again
        emit logoutRequested();
    }
}
