#ifndef TRAVELAGENCYUI_H
#define TRAVELAGENCYUI_H

#include <QMainWindow>
#include <QTableWidget>
#include <QDialog>
#include <QFormLayout>
#include <QInputDialog>
#include <QMessageBox>
#include <QFileDialog>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QDialogButtonBox>
#include <QWebEngineView>
#include <QTabWidget>
#include <memory>
#include "travelagency.h"
#include "check.h"
#include <QCheckBox>
#include <QListWidget>
class TravelAgencyUI : public QMainWindow {
    Q_OBJECT
public:
    TravelAgencyUI(QWidget *parent = nullptr);
    ~TravelAgencyUI();

private slots:
    void searchCustomer();
    void showTravelDetails(QTableWidgetItem *item);
    void showEditableBookingDetails(std::shared_ptr<Booking> booking);
    void saveData();
    void openFile();
    void runCheck(bool showSuccessMessage = true);
    void configureChecks();
    void showCheckResults();

private:
    std::shared_ptr<TravelAgency> travelAgency;
    QTableWidget *travelsTable = nullptr;
    QTableWidget *bookingsTable = nullptr;
    QAction *saveAction;
    Check* check;

    void setupUI();
    void showCustomerDetails(std::shared_ptr<Customer> customer);
    void showTravelWithMap(std::shared_ptr<Travel> travel);
};

#endif // TRAVELAGENCYUI_H
