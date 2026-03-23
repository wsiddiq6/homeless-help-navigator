TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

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
        main.cpp \
        testingpurposes.cpp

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
    testingpurposes.h
