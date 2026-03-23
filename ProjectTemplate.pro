TEMPLATE = app

QT += core gui widgets

CONFIG += c++17
CONFIG -= app_bundle
CONFIG -= console

# ---- Sources ----
SOURCES += \
    Admin.cpp \
    Cart.cpp \
    CatalogItem.cpp \
    Donation.cpp \
    DonationKind.cpp \
    DonationRepository.cpp \
    DonationService.cpp \
    Donor.cpp \
    Hotspot.cpp \
    HotspotService.cpp \
    ImpactLedger.cpp \
    ImportExportService.cpp \
    Item.cpp \
    MList.cpp \
    NotificationService.cpp \
    Receipt.cpp \
    ReceiptWriter.cpp \
    Report.cpp \
    RoutePlan.cpp \
    SignUp.cpp \
    Stop.cpp \
    datamanager.cpp \
    donationview.cpp \
    historyview.cpp \
    impactdialog.cpp \
    loginwindow.cpp \
    main.cpp \
    mainwindow.cpp \
    mapview.cpp \
    paymentdialog.cpp \
    sessionmanager.cpp \
    adminpanel.cpp \
    testingpurposes.cpp

# ---- Headers ----
HEADERS += \
    Admin.h \
    Cart.h \
    CatalogItem.h \
    Donation.h \
    DonationKind.h \
    DonationRepository.h \
    DonationService.h \
    Donor.h \
    Hotspot.h \
    HotspotService.h \
    ImpactLedger.h \
    ImportExportService.h \
    MList.h \
    NotificationService.h \
    Receipt.h \
    ReceiptWriter.h \
    Report.h \
    RoutePlan.h \
    SignUp.h \
    Stop.h \
    datamanager.h \
    donationview.h \
    historyview.h \
    impactdialog.h \
    loginwindow.h \
    mainwindow.h \
    mapview.h \
    paymentdialog.h \
    sessionmanager.h \
    adminpanel.h \
    testingpurposes.h

# ---- UI Forms ----
FORMS += \
    adminpanel.ui \
    donationview.ui \
    historyview.ui \
    impactdialog.ui \
    loginwindow.ui \
    mainwindow.ui \
    mapview.ui \
    paymentdialog.ui
