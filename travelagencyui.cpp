#include "travelagencyui.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QLabel>
#include <QVBoxLayout>
#include <QHeaderView>
#include <QApplication>
#include <QDialogButtonBox>
#include <QLineEdit>
#include <QFormLayout>
#include <QSpinBox>
#include <QComboBox>
#include <QPushButton>
#include <QWebEngineView>
#include <QTabWidget>
#include <QJsonDocument>
#include <QWebEngineSettings>
#include <QDesktopServices>
#include <QUrl>
#include <QJsonObject>

TravelAgencyUI::TravelAgencyUI(QWidget *parent)
    : QMainWindow(parent) {
    travelAgency = std::make_shared<TravelAgency>();
    setupUI();

}

TravelAgencyUI::~TravelAgencyUI() {
    delete check;
}

void TravelAgencyUI::setupUI() {
    // Menü erstellen
    QMenu *fileMenu = menuBar()->addMenu("Datei");
    QAction *openAction = fileMenu->addAction("Öffnen");
    saveAction = fileMenu->addAction("Speichern");
    saveAction->setEnabled(false);
    QAction *exitAction = fileMenu->addAction("Beenden");

    QMenu *editMenu = menuBar()->addMenu("Bearbeiten");
    QAction *searchAction = editMenu->addAction("Kundensuche");
    QAction *checkAction = editMenu->addAction("Konsistenzprüfung");

    // Toolbar
    QToolBar *toolBar = addToolBar("Werkzeuge");
    toolBar->addAction(searchAction);
    toolBar->addAction(checkAction);

    // Statusbar
    statusBar()->showMessage("Bereit");

    // Verbindungen
    connect(openAction, &QAction::triggered, this, &TravelAgencyUI::openFile);
    connect(saveAction, &QAction::triggered, this, &TravelAgencyUI::saveData);
    connect(exitAction, &QAction::triggered, qApp, &QApplication::quit);
    connect(searchAction, &QAction::triggered, this, &TravelAgencyUI::searchCustomer);
    //connect(checkAction, &QAction::triggered, this, &TravelAgencyUI::runCheck);
    connect(checkAction, &QAction::triggered, [this]() {
        this->runCheck(true); // Manuelle Prüfung mit Erfolgsmeldung
    });
    connect(travelAgency.get(), &TravelAgency::dataModified, [this]() {
        saveAction->setEnabled(true);
        statusBar()->showMessage("Ungespeicherte Änderungen", 3000);
    });

    // Check initialisieren
    check = new Check(travelAgency, this);
    // AUTOMATISCHE Prüfung bei Änderungen (NEU)
    connect(travelAgency.get(), &TravelAgency::dataModified, [this]() {
        this->runCheck(false); // Keine Erfolgsmeldung bei automatischer Prüfung
    });

    setWindowTitle("Reisebüro-Software");
    resize(800, 600);
    // In setupUI() hinzufügen
    QMenu *settingsMenu = menuBar()->addMenu("Einstellungen");
    QAction *configChecksAction = settingsMenu->addAction("Konsistenzprüfung konfigurieren");
    connect(configChecksAction, &QAction::triggered, this, &TravelAgencyUI::configureChecks);

    QAction *showResultsAction = editMenu->addAction("Ergebnisse anzeigen");
    connect(showResultsAction, &QAction::triggered, this, &TravelAgencyUI::showCheckResults);
}
// Neue Methoden
void TravelAgencyUI::configureChecks() {
    QDialog dialog(this);
    dialog.setWindowTitle("Konsistenzprüfung konfigurieren");
    QFormLayout layout(&dialog);

    QCheckBox *cb1 = new QCheckBox("Überlappende Reisen", &dialog);
    cb1->setChecked(true);
    layout.addRow(cb1);

    QCheckBox *cb2 = new QCheckBox("Fehlende Hotels", &dialog);
    cb2->setChecked(true);
    layout.addRow(cb2);

    QCheckBox *cb3 = new QCheckBox("Überlappende Hotels", &dialog);
    cb3->setChecked(true);
    layout.addRow(cb3);

    QCheckBox *cb4 = new QCheckBox("Überlappende Mietwagen", &dialog);
    cb4->setChecked(true);
    layout.addRow(cb4);

    QDialogButtonBox buttons(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);
    layout.addWidget(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted, [&]() {
        check->setCheckTravelsDisjunct(cb1->isChecked());
        check->setCheckMissingHotels(cb2->isChecked());
        check->setCheckOverlappingHotels(cb3->isChecked());
        check->setCheckOverlappingRentalCars(cb4->isChecked());
        dialog.accept();
    });
    connect(&buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    dialog.exec();
}

void TravelAgencyUI::showCheckResults() {
    const auto& results = travelAgency->getCheckResults();

    QDialog dialog(this);
    dialog.setWindowTitle("Konsistenzprüfungsergebnisse");
    dialog.resize(800, 400);

    QVBoxLayout layout(&dialog);
    QTableWidget *table = new QTableWidget(&dialog);

    // Tabelle konfigurieren
    table->setColumnCount(2);
    table->setHorizontalHeaderLabels(QStringList() << "Fehlertyp" << "Beschreibung");
    table->setRowCount(results.size());
    table->horizontalHeader()->setSectionResizeMode(0, QHeaderView::ResizeToContents);
    table->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Stretch);

    // Daten in Tabelle eintragen
    for (int i = 0; i < results.size(); i++) {
        const auto& result = results[i];

        QTableWidgetItem *typeItem = new QTableWidgetItem(result.first);
        QTableWidgetItem *descItem = new QTableWidgetItem(result.second);

        // Fehlertyp-Spalte nicht editierbar machen
        typeItem->setFlags(typeItem->flags() ^ Qt::ItemIsEditable);

        table->setItem(i, 0, typeItem);
        table->setItem(i, 1, descItem);
    }

    layout.addWidget(table);

    // "OK"-Button hinzufügen
    QDialogButtonBox buttonBox(QDialogButtonBox::Ok, &dialog);
    layout.addWidget(&buttonBox);
    connect(&buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);

    dialog.exec();
}

void TravelAgencyUI::openFile() {
    QString path = QFileDialog::getOpenFileName(this, "Datei öffnen", "", "JSON (*.json)");
    if (!path.isEmpty()) {
        if (travelAgency->readFile(path)) {
            statusBar()->showMessage("Datei erfolgreich geladen", 3000);
            travelAgency->readIataCodes("C:/Users/moazi/Downloads/iatacodes.json");
        }
    }
}

void TravelAgencyUI::searchCustomer() {
    bool ok;
    int id = QInputDialog::getInt(this, "Kundensuche", "Kunden-ID:", 0, 0, 1000000, 1, &ok);

    if (!ok) return;

    auto customer = travelAgency->findCustomer(id);
    if (!customer) {
        QMessageBox::warning(this, "Fehler",
                             QString("Kunde mit ID %1 nicht gefunden!").arg(id));
        return;
    }

    showCustomerDetails(customer);
}

void TravelAgencyUI::showCustomerDetails(std::shared_ptr<Customer> customer) {
    QDialog dialog(this);
    dialog.setWindowTitle("Kundendetails");
    QVBoxLayout layout(&dialog);

    QLabel infoLabel(QString("Kunde #%1: %2").arg(customer->getId()).arg(customer->getName()));
    layout.addWidget(&infoLabel);

    travelsTable = new QTableWidget(&dialog);
    travelsTable->setColumnCount(3);
    travelsTable->setHorizontalHeaderLabels({"ID", "Startdatum", "Enddatum"});
    travelsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    travelsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    const auto& travels = customer->getTravels();
    travelsTable->setRowCount(travels.size());

    for (int i = 0; i < travels.size(); ++i) {
        auto t = travels[i];
        travelsTable->setItem(i, 0, new QTableWidgetItem(QString::number(t->getId())));
        travelsTable->setItem(i, 1, new QTableWidgetItem(t->getStartDate().toString("dd.MM.yyyy")));
        travelsTable->setItem(i, 2, new QTableWidgetItem(t->getEndDate().toString("dd.MM.yyyy")));
    }

    layout.addWidget(travelsTable);
    connect(travelsTable, &QTableWidget::itemDoubleClicked, this, &TravelAgencyUI::showTravelDetails);
    dialog.exec();
}

void TravelAgencyUI::showTravelDetails(QTableWidgetItem *item) {
    long travelId = travelsTable->item(item->row(), 0)->text().toLong();
    auto travel = travelAgency->findTravel(travelId);
    if (travel) {
        showTravelWithMap(travel);
    }
}

void TravelAgencyUI::showTravelWithMap(std::shared_ptr<Travel> travel) {
    QDialog dialog(this);
    dialog.setWindowTitle("Reisedetails mit Karte");
    dialog.resize(1200, 800);

    QTabWidget* tabWidget = new QTabWidget(&dialog);
    QVBoxLayout layout(&dialog);
    layout.addWidget(tabWidget);

    // Tab 1: Buchungen
    QWidget* tableTab = new QWidget;
    QVBoxLayout tableLayout(tableTab);
    bookingsTable = new QTableWidget(tableTab);
    bookingsTable->setColumnWidth(0, 40);
    bookingsTable->setColumnCount(4);
    bookingsTable->setHorizontalHeaderLabels({"", "Start", "Ende", "Preis"});
    bookingsTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    bookingsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    const auto& bookings = travel->getBookings();
    bookingsTable->setRowCount(bookings.size());

    for (int i = 0; i < bookings.size(); ++i) {
        auto b = bookings[i];
        QTableWidgetItem* iconItem = new QTableWidgetItem();

        if (std::dynamic_pointer_cast<FlightBooking>(b)) {
            iconItem->setText("✈️");
        }
        else if (std::dynamic_pointer_cast<HotelBooking>(b)) {
            iconItem->setText("🏨");
        }
        else if (std::dynamic_pointer_cast<RentalCarReservation>(b)) {
            iconItem->setText("🚗");
        }
        else if (std::dynamic_pointer_cast<TrainTicket>(b)) {
            iconItem->setText("🚆");
        }

        bookingsTable->setItem(i, 0, iconItem);
        bookingsTable->setItem(i, 1, new QTableWidgetItem(b->getFromDate().toString("dd.MM.yyyy")));
        bookingsTable->setItem(i, 2, new QTableWidgetItem(b->getToDate().toString("dd.MM.yyyy")));
        bookingsTable->setItem(i, 3, new QTableWidgetItem(QString::number(b->getPrice(), 'f', 2) + " €"));
    }

    tableLayout.addWidget(bookingsTable);
    connect(bookingsTable, &QTableWidget::itemDoubleClicked, this, [this, travel](QTableWidgetItem *item) {
        int row = item->row();
        const auto& bookings = travel->getBookings();
        if (row >= 0 && row < bookings.size()) {
            showEditableBookingDetails(bookings[row]);
        }
    });
    tabWidget->addTab(tableTab, "Buchungen");

    // Tab 2: Karte
    QWidget* mapTab = new QWidget;
    QVBoxLayout mapLayout(mapTab);

    QWebEngineView* webView = new QWebEngineView(mapTab);
    webView->settings()->setAttribute(QWebEngineSettings::JavascriptEnabled, true);
    webView->settings()->setAttribute(QWebEngineSettings::LocalContentCanAccessRemoteUrls, true);

    // GeoJSON generieren
    QJsonObject geojson = travel->getGeoJson();
    QString geoJsonString = QString::fromUtf8(QJsonDocument(geojson).toJson());

    // URL für geojson.io erstellen
    QString baseUrl = "https://geojson.io/#data=data:application/json,";
    QString encoded = QUrl::toPercentEncoding(geoJsonString);
    QString finalUrl = baseUrl + encoded;

    // In WebEngineView laden
    webView->load(QUrl(finalUrl));

    mapLayout.addWidget(webView);

    // Alternative: In externem Browser öffnen
    QPushButton* openBrowserBtn = new QPushButton("In externem Browser öffnen", mapTab);
    connect(openBrowserBtn, &QPushButton::clicked, [finalUrl]() {
        QDesktopServices::openUrl(QUrl(finalUrl));
    });
    mapLayout.addWidget(openBrowserBtn);

    tabWidget->addTab(mapTab, "Karte");

    dialog.exec();
}

void TravelAgencyUI::showEditableBookingDetails(std::shared_ptr<Booking> booking) {
    QDialog dialog(this);
    dialog.setWindowTitle("Buchungsdetails bearbeiten");
    QFormLayout layout(&dialog);

    layout.addRow("ID:", new QLabel(QString::number(booking->getId())));

    QDoubleSpinBox* priceEdit = new QDoubleSpinBox;
    priceEdit->setRange(0, 100000);
    priceEdit->setValue(booking->getPrice());
    priceEdit->setSuffix(" €");
    layout.addRow("Preis:", priceEdit);

    QComboBox* classCombo = nullptr;
    QLineEdit* fromDestEdit = nullptr;
    QLineEdit* toDestEdit = nullptr;
    QLabel* fromAirportName = nullptr;
    QLabel* toAirportName = nullptr;

    if (auto flight = std::dynamic_pointer_cast<FlightBooking>(booking)) {
        fromDestEdit = new QLineEdit(flight->getFromDest());
        fromAirportName = new QLabel;
        toDestEdit = new QLineEdit(flight->getToDest());
        toAirportName = new QLabel;

        auto updateAirportNames = [&]() {
            auto fromAirport = travelAgency->getAirport(fromDestEdit->text());
            auto toAirport = travelAgency->getAirport(toDestEdit->text());

            fromAirportName->setText(fromAirport ? fromAirport->getName() : "Ungültiger IATA-Code");
            fromAirportName->setStyleSheet(fromAirport ? "" : "color: red;");
            toAirportName->setText(toAirport ? toAirport->getName() : "Ungültiger IATA-Code");
            toAirportName->setStyleSheet(toAirport ? "" : "color: red;");
        };

        updateAirportNames();

        connect(fromDestEdit, &QLineEdit::textChanged, updateAirportNames);
        connect(toDestEdit, &QLineEdit::textChanged, updateAirportNames);

        layout.addRow("Von (Code):", fromDestEdit);
        layout.addRow("Flughafen:", fromAirportName);
        layout.addRow("Nach (Code):", toDestEdit);
        layout.addRow("Flughafen:", toAirportName);
        layout.addRow("Airline:", new QLineEdit(flight->getAirline()));

        classCombo = new QComboBox;
        classCombo->addItems({"Y", "W", "J", "F"});
        classCombo->setCurrentText(flight->getBookingClass());
        layout.addRow("Buchungsklasse:", classCombo);
    }
    else if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
        layout.addRow("Hotel:", new QLineEdit(hotel->getHotel()));
        layout.addRow("Ort:", new QLineEdit(hotel->getTown()));

        classCombo = new QComboBox;
        classCombo->addItems({"EZ", "DZ", "SU", "AP"});
        classCombo->setCurrentText(hotel->getRoomType());
        layout.addRow("Zimmertyp:", classCombo);
    }
    else if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(booking)) {
        layout.addRow("Firma:", new QLineEdit(car->getCompany()));
        layout.addRow("Abholort:", new QLineEdit(car->getPickupLocation()));
        layout.addRow("Rückgabeort:", new QLineEdit(car->getReturnLocation()));
        layout.addRow("Fahrzeugklasse:", new QLineEdit(car->getVehicleClass()));
    }
    else if (auto train = std::dynamic_pointer_cast<TrainTicket>(booking)) {
        layout.addRow("Von:", new QLineEdit(train->getFromStation()));
        layout.addRow("Nach:", new QLineEdit(train->getToStation()));
        layout.addRow("Abfahrtszeit:", new QLineEdit(train->getDepartureTime()));
        layout.addRow("Ankunftszeit:", new QLineEdit(train->getArrivalTime()));

        classCombo = new QComboBox;
        classCombo->addItems({"SSP1", "SSP2", "SP1", "SP2", "FP1", "FP2"});
        classCombo->setCurrentText(train->getTicketClass());
        layout.addRow("Ticketklasse:", classCombo);
    }

    // Button-Box
    QDialogButtonBox buttonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dialog);
    buttonBox.button(QDialogButtonBox::Save)->setEnabled(false);
    layout.addWidget(&buttonBox);

    // Änderungserkennung
    auto enableSave = [&]() { buttonBox.button(QDialogButtonBox::Save)->setEnabled(true); };
    connect(priceEdit, QOverload<double>::of(&QDoubleSpinBox::valueChanged), enableSave);

    // Alle LineEdits verbinden
    for (int i = 0; i < layout.rowCount(); ++i) {
        if (QLineEdit* lineEdit = qobject_cast<QLineEdit*>(layout.itemAt(i, QFormLayout::FieldRole)->widget())) {
            connect(lineEdit, &QLineEdit::textChanged, enableSave);
        }
    }

    if (classCombo) {
        connect(classCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), enableSave);
    }

    // Speichern
    connect(&buttonBox, &QDialogButtonBox::accepted, [&]() {
        booking->setPrice(priceEdit->value());

        if (auto flight = std::dynamic_pointer_cast<FlightBooking>(booking)) {
            flight->setFromDest(fromDestEdit->text());
            flight->setToDest(toDestEdit->text());
            flight->setAirline(qobject_cast<QLineEdit*>(layout.itemAt(5, QFormLayout::FieldRole)->widget())->text());
            flight->setBookingClass(classCombo->currentText());
        }
        else if (auto hotel = std::dynamic_pointer_cast<HotelBooking>(booking)) {
            hotel->setHotel(qobject_cast<QLineEdit*>(layout.itemAt(1, QFormLayout::FieldRole)->widget())->text());
            hotel->setTown(qobject_cast<QLineEdit*>(layout.itemAt(3, QFormLayout::FieldRole)->widget())->text());
            hotel->setRoomType(classCombo->currentText());
        }
        else if (auto car = std::dynamic_pointer_cast<RentalCarReservation>(booking)) {
            car->setCompany(qobject_cast<QLineEdit*>(layout.itemAt(1, QFormLayout::FieldRole)->widget())->text());
            car->setPickupLocation(qobject_cast<QLineEdit*>(layout.itemAt(3, QFormLayout::FieldRole)->widget())->text());
            car->setReturnLocation(qobject_cast<QLineEdit*>(layout.itemAt(5, QFormLayout::FieldRole)->widget())->text());
            car->setVehicleClass(qobject_cast<QLineEdit*>(layout.itemAt(7, QFormLayout::FieldRole)->widget())->text());
        }
        else if (auto train = std::dynamic_pointer_cast<TrainTicket>(booking)) {
            train->setFromStation(qobject_cast<QLineEdit*>(layout.itemAt(1, QFormLayout::FieldRole)->widget())->text());
            train->setToStation(qobject_cast<QLineEdit*>(layout.itemAt(3, QFormLayout::FieldRole)->widget())->text());
            train->setDepartureTime(qobject_cast<QLineEdit*>(layout.itemAt(5, QFormLayout::FieldRole)->widget())->text());
            train->setArrivalTime(qobject_cast<QLineEdit*>(layout.itemAt(7, QFormLayout::FieldRole)->widget())->text());
            train->setTicketClass(classCombo->currentText());
        }

        travelAgency->setModified();
        dialog.accept();
    });

    connect(&buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    dialog.exec();
}

void TravelAgencyUI::saveData() {
    QString path = QFileDialog::getSaveFileName(this, "Speichern", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    if (travelAgency->saveToJson(path)) {
        statusBar()->showMessage("Daten erfolgreich gespeichert", 3000);
        saveAction->setEnabled(false);
    }
}

void TravelAgencyUI::runCheck(bool showSuccessMessage) {
    QString message;
    (*check)(message); // Führt alle Checks aus und speichert Ergebnisse

    if (!travelAgency->getCheckResults().isEmpty()) {
        showCheckResults(); // Zeigt alle Ergebnisse in der Liste an
    } else if (showSuccessMessage) {
        QMessageBox::information(this, "Konsistenzprüfung", "Keine Probleme gefunden");
    }
}
