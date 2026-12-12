
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QTableWidget>
#include <QTextEdit>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "structures.h"

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void handleLogin();
    void handleLogout();
    void switchPage(int index);

    void addPatient();
    void editSelectedPatient();
    void viewSelectedPatientDetails();
    void reassignSelectedPatientDoctor();
    void deleteSelectedPatient();
    void exportPatientsCSV();

    void addDoctor();
    void deleteDoctor();
    void viewDoctorPatients();

    void addNurse();
    void deleteNurse();

    void updatePatientStatus(int patientId, const QString& newStatus);
    void printReport();
    void refreshAll();

private:
    QStackedWidget* rootStack;
    QWidget* loginPage;
    QWidget* mainPage;

    QLineEdit* userInput;
    QLineEdit* passInput;
    QLabel* loginError;

    QLabel* currentUserLabel;
    QStackedWidget* pageStack;
    QList<QPushButton*> navButtons;

    QLabel* statTotalPatients;
    QLabel* statWaiting;
    QLabel* statConsultation;
    QLabel* statCompleted;
    QLabel* statCritical;
    QLabel* statAvailDoctors;
    QLabel* statAvailNurses;
    QTableWidget* overviewTable;

    QLineEdit* patientNameInput;
    QSpinBox* patientAgeInput;
    QComboBox* patientPriorityBox;
    QComboBox* patientDoctorBox;
    QComboBox* patientNurseBox;
    QLineEdit* patientNoteInput;
    QLineEdit* patientSearchInput;
    QTableWidget* patientsTable;
    QList<int> displayedPatientIds;

    QComboBox* queueDoctorFilter;
    QTableWidget* queueTable;

    QLineEdit* docNameInput;
    QComboBox* docSpecBox;
    QComboBox* docAvailBox;
    QComboBox* docFilterSpecBox;
    QComboBox* docFilterAvailBox;
    QTableWidget* doctorsTable;
    QList<int> displayedDoctorIds;

    QLineEdit* nurseNameInput;
    QComboBox* nurseSpecBox;
    QComboBox* nurseShiftBox;
    QComboBox* nurseAvailBox;
    QTableWidget* nursesTable;

    QTableWidget* deptTable;
    QTableWidget* completedTable;
    QTextEdit* reportView;

    QList<Doctor> doctors;
    QList<Nurse> nurses;
    QList<Patient> patients;
    CompletedList completedHistory;
    ActionStack actionHistory;
    CheckInQueue checkInQueue;
    int nextId;
    int patientAutoCounter;
    int seqCounter;

    void loadStyle();
    void seedData();
    void buildLoginUI();
    void buildMainUI();
    QWidget* buildOverviewPage();
    QWidget* buildPatientsPage();
    QWidget* buildQueuePage();
    QWidget* buildDoctorsPage();
    QWidget* buildNursesPage();
    QWidget* buildDepartmentsPage();
    QWidget* buildCompletedPage();
    QWidget* buildReportsPage();

    int rankFromPriority(const QString& p) const;
    QString doctorNameById(int id) const;
    QString doctorSpecialtyById(int id) const;
    QString nurseNameById(int id) const;
    int findPatientIndexById(int id) const;
    int selectedPatientIdFromTable() const;
    QString buildReportText() const;
};

#endif // MAINWINDOW_H