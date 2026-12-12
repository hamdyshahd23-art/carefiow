#include "mainwindow.h"
#include <QApplication>
#include <QFile>
#include <QDate>
#include <QTime>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QFileDialog>
#include <QTextStream>
#include <QStyle>
#include<QPixmap>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), nextId(10), patientAutoCounter(1001), seqCounter(1) {
    loadStyle();
    seedData();

    rootStack = new QStackedWidget(this);
    setCentralWidget(rootStack);

    buildLoginUI();
    buildMainUI();

    rootStack->setCurrentWidget(loginPage);
    resize(1420, 940);
    setWindowTitle("CareFlow - Hospital Management System");
}

MainWindow::~MainWindow() {}

void MainWindow::loadStyle() {
    QFile file(":/new/prefix1/style.qss");
    if (file.open(QFile::ReadOnly)) {
        qApp->setStyleSheet(QString::fromUtf8(file.readAll()));
        file.close();
    }
}

void MainWindow::seedData() {
    doctors.append({1, "Dr. Sara Hassan", "Emergency Medicine", "Available"});
    doctors.append({2, "Dr. Omar Adel", "Cardiology", "Available"});
    doctors.append({3, "Dr. Nour Samir", "Internal Medicine", "Busy"});

    nurses.append({1, "Mona Kamal", "Emergency Medicine", "Morning", "Available"});
    nurses.append({2, "Heba Tarek", "Cardiology", "Evening", "Available"});
}

int MainWindow::rankFromPriority(const QString& p) const {
    if (p == "Critical") return 0;
    if (p == "Urgent") return 1;
    return 2;
}

QString MainWindow::doctorNameById(int id) const {
    for (int i = 0; i < doctors.size(); ++i) {
        if (doctors[i].id == id) return doctors[i].name;
    }
    return "Not assigned";
}

QString MainWindow::doctorSpecialtyById(int id) const {
    for (int i = 0; i < doctors.size(); ++i) {
        if (doctors[i].id == id) return doctors[i].specialty;
    }
    return "General Medicine";
}

QString MainWindow::nurseNameById(int id) const {
    if (id <= 0) return "None";
    for (int i = 0; i < nurses.size(); ++i) {
        if (nurses[i].id == id) return nurses[i].name;
    }
    return "None";
}

int MainWindow::findPatientIndexById(int id) const {
    if (binarySearchPatientById(patients, id) == -1) return -1;
    for (int i = 0; i < patients.size(); ++i) {
        if (patients[i].id == id) return i;
    }
    return -1;
}

int MainWindow::selectedPatientIdFromTable() const {
    int row = patientsTable->currentRow();
    if (row < 0 || row >= displayedPatientIds.size()) return -1;
    return displayedPatientIds[row];
}

void MainWindow::buildLoginUI() {
    loginPage = new QWidget(this);
    QVBoxLayout* outer = new QVBoxLayout(loginPage);
    //outer->setAlignment(Qt::AlignCenter);
    outer->setObjectName("loginouter");

    loginPage->setObjectName("loginPage");


    QWidget* card = new QWidget(loginPage);
    card->setObjectName("loginCard");
    card->setFixedWidth(390);


    QVBoxLayout* lay = new QVBoxLayout(card);
    lay->setContentsMargins(24, 24, 24, 24);
    lay->setSpacing(10);

    QLabel* title = new QLabel("CareFlow", card);
    title->setObjectName("pageTitle");

    QLabel* sub = new QLabel("5 authorized accounts (user1..user5 · pass: 1234)", card);
    sub->setObjectName("pageHint");

    userInput = new QLineEdit(card);
    userInput->setPlaceholderText("Username (user1)");

    passInput = new QLineEdit(card);
    passInput->setPlaceholderText("Password (1234)");
    passInput->setEchoMode(QLineEdit::Password);

    loginError = new QLabel("Invalid username or password.", card);
    loginError->setStyleSheet("background: transparent; color: #c44f4b; font-size: 12px;");
    loginError->hide();

    QPushButton* loginBtn = new QPushButton("Sign in", card);
    loginBtn->setObjectName("primaryBtn");
    connect(loginBtn, &QPushButton::clicked, this, &MainWindow::handleLogin);
    connect(passInput, &QLineEdit::returnPressed, this, &MainWindow::handleLogin);

    lay->addWidget(title);
    lay->addWidget(sub);
    lay->addSpacing(6);
    lay->addWidget(new QLabel("Username", card));
    lay->addWidget(userInput);
    lay->addWidget(new QLabel("Password", card));
    lay->addWidget(passInput);
    lay->addWidget(loginError);
    lay->addSpacing(4);
    lay->addWidget(loginBtn);

    outer->addStretch(3);

    QHBoxLayout* row = new QHBoxLayout();
    row->addStretch(4);
    row->addWidget(card);
    row->addStretch(4);
    outer->addLayout(row);

    outer->addStretch(1);

    rootStack->addWidget(loginPage);;
}

void MainWindow::handleLogin() {
    QString u = userInput->text().trimmed().toLower();
    QString p = passInput->text();

    bool validUser = (u == "user1" || u == "user2" || u == "user3" || u == "user4" || u == "user5");
    if (validUser && p == "1234") {
        loginError->hide();
        currentUserLabel->setText("Signed in: " + u);
        userInput->clear();
        passInput->clear();
        rootStack->setCurrentWidget(mainPage);
        refreshAll();
    } else {
        loginError->show();
    }
}

void MainWindow::handleLogout() {
    rootStack->setCurrentWidget(loginPage);
}

void MainWindow::buildMainUI() {
    mainPage = new QWidget(this);
    QHBoxLayout* rootLay = new QHBoxLayout(mainPage);
    rootLay->setContentsMargins(0, 0, 0, 0);
    rootLay->setSpacing(0);

    QWidget* sidebar = new QWidget(mainPage);
    sidebar->setObjectName("sidebar");
    sidebar->setFixedWidth(215);

    QVBoxLayout* sideLay = new QVBoxLayout(sidebar);
    sideLay->setContentsMargins(14, 22, 14, 18);
    sideLay->setSpacing(20);

    QLabel* brand = new QLabel("CareFlow", sidebar);
    brand->setObjectName("brandTitle");
    QLabel* brandSub = new QLabel("HOSPITAL SYSTEM", sidebar);
    brandSub->setObjectName("brandSub");

    QLabel* secLabel = new QLabel("WORKSPACE", sidebar);
    secLabel->setObjectName("navSection");

    sideLay->addWidget(brand);
    sideLay->addWidget(brandSub);
    sideLay->addSpacing(14);
    sideLay->addWidget(secLabel);

    QStringList items = {
        "Overview", "Patients", "Triage Queue",
        "Doctors", "Nurses", "Departments", "Completed", "Reports"
    };

    for (int i = 0; i < items.size(); ++i) {
        QPushButton* btn = new QPushButton(items[i], sidebar);
        btn->setObjectName("navBtn");
        btn->setProperty("active", i == 0 ? "true" : "false");
        connect(btn, &QPushButton::clicked, this, [this, i]() {
            switchPage(i);
        });
        navButtons.append(btn);
        sideLay->addWidget(btn);
    }



    sideLay->addStretch();

    QLabel* logoLabel = new QLabel(sidebar);


    QPixmap pix(":/new/prefix1/logoo.png");


    logoLabel->setPixmap(pix.scaled(100, 100, Qt::KeepAspectRatio, Qt::SmoothTransformation));


    logoLabel->setAlignment(Qt::AlignCenter);

    logoLabel->setStyleSheet(
        "background: transparent;"
        "margin-bottom: 20px;"
        );


    sideLay->addWidget(logoLabel, 0, Qt::AlignHCenter);

    QVBoxLayout* rightLay = new QVBoxLayout();
    rightLay->setContentsMargins(0, 0, 0, 0);
    rightLay->setSpacing(0);

    QWidget* topbar = new QWidget(mainPage);
    topbar->setObjectName("topbar");
    topbar->setFixedHeight(60);

    QHBoxLayout* topLay = new QHBoxLayout(topbar);
    topLay->setContentsMargins(24, 0, 24, 0);

    currentUserLabel = new QLabel("Signed in: user1", topbar);
    currentUserLabel->setObjectName("mutedText");

    QPushButton* logoutBtn = new QPushButton("Logout", topbar);
    logoutBtn->setObjectName("secondaryBtn");
    connect(logoutBtn, &QPushButton::clicked, this, &MainWindow::handleLogout);

    topLay->addWidget(currentUserLabel);
    topLay->addStretch();
    topLay->addWidget(logoutBtn);

    pageStack = new QStackedWidget(mainPage);
    pageStack->addWidget(buildOverviewPage());
    pageStack->addWidget(buildPatientsPage());
    pageStack->addWidget(buildQueuePage());
    pageStack->addWidget(buildDoctorsPage());
    pageStack->addWidget(buildNursesPage());
    pageStack->addWidget(buildDepartmentsPage());
    pageStack->addWidget(buildCompletedPage());
    pageStack->addWidget(buildReportsPage());

    rightLay->addWidget(topbar);
    rightLay->addWidget(pageStack);

    rootLay->addWidget(sidebar);
    rootLay->addLayout(rightLay);

    rootStack->addWidget(mainPage);
}

void MainWindow::switchPage(int index) {
    if (!pageStack || index < 0 || index >= pageStack->count()) return;
    pageStack->setCurrentIndex(index);
    for (int i = 0; i < navButtons.size(); ++i) {
        navButtons[i]->setProperty("active", i == index ? "true" : "false");
        navButtons[i]->style()->unpolish(navButtons[i]);
        navButtons[i]->style()->polish(navButtons[i]);
        navButtons[i]->update();
    }
    refreshAll();
}

QWidget* MainWindow::buildOverviewPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(14);

    QLabel* h1 = new QLabel("Dashboard Overview", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    auto makeStat = [&](QHBoxLayout* row, const QString& labelText, QLabel*& valPtr) {
        QWidget* box = new QWidget(page);
        box->setObjectName("statCard");
        QVBoxLayout* bLay = new QVBoxLayout(box);
        bLay->setContentsMargins(14, 12, 14, 12);
        QLabel* lbl = new QLabel(labelText, box);
        lbl->setObjectName("mutedText");
        valPtr = new QLabel("0", box);
        valPtr->setObjectName("statValue");
        bLay->addWidget(lbl);
        bLay->addWidget(valPtr);
        row->addWidget(box);
    };

    QHBoxLayout* row1 = new QHBoxLayout();
    row1->setSpacing(12);
    makeStat(row1, "Total Patients", statTotalPatients);
    makeStat(row1, "Waiting Patients", statWaiting);
    makeStat(row1, "In Consultation", statConsultation);
    makeStat(row1, "Completed Cases", statCompleted);
    lay->addLayout(row1);

    QHBoxLayout* row2 = new QHBoxLayout();
    row2->setSpacing(12);
    makeStat(row2, "Critical Cases", statCritical);
    makeStat(row2, "Available Doctors", statAvailDoctors);
    makeStat(row2, "Available Nurses", statAvailNurses);
    lay->addLayout(row2);

    overviewTable = new QTableWidget(0, 5, page);
    overviewTable->setHorizontalHeaderLabels({"Patient ID", "Patient", "Priority", "Doctor", "Arrival"});
    overviewTable->horizontalHeader()->setStretchLastSection(true);
    overviewTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(overviewTable);

    return page;
}

QWidget* MainWindow::buildPatientsPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Patients", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    QWidget* formCard = new QWidget(page);
    formCard->setObjectName("card");
    QVBoxLayout* cardLay = new QVBoxLayout(formCard);
    cardLay->setContentsMargins(12, 12, 12, 12);
    cardLay->setSpacing(8);

    QHBoxLayout* fRow1 = new QHBoxLayout();
    patientNameInput = new QLineEdit(formCard);
    patientNameInput->setPlaceholderText("Patient full name *");

    patientAgeInput = new QSpinBox(formCard);
    patientAgeInput->setRange(0, 120);
    patientAgeInput->setValue(25);
    patientAgeInput->setPrefix("Age: ");

    patientPriorityBox = new QComboBox(formCard);
    patientPriorityBox->addItems({"Normal", "Urgent", "Critical"});

    patientDoctorBox = new QComboBox(formCard);
    patientNurseBox = new QComboBox(formCard);

    fRow1->addWidget(patientNameInput, 2);
    fRow1->addWidget(patientAgeInput, 1);
    fRow1->addWidget(patientPriorityBox, 1);
    fRow1->addWidget(patientDoctorBox, 2);
    fRow1->addWidget(patientNurseBox, 2);

    QHBoxLayout* fRow2 = new QHBoxLayout();
    patientNoteInput = new QLineEdit(formCard);
    patientNoteInput->setPlaceholderText("Short medical note (optional)");

    QPushButton* addBtn = new QPushButton("+ Add Patient", formCard);
    addBtn->setObjectName("primaryBtn");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addPatient);

    fRow2->addWidget(patientNoteInput, 3);
    fRow2->addWidget(addBtn, 1);

    cardLay->addLayout(fRow1);
    cardLay->addLayout(fRow2);
    lay->addWidget(formCard);

    QHBoxLayout* toolsRow = new QHBoxLayout();
    patientSearchInput = new QLineEdit(page);
    patientSearchInput->setPlaceholderText("Search by name or Patient ID...");
    connect(patientSearchInput, &QLineEdit::textChanged, this, &MainWindow::refreshAll);

    QPushButton* editBtn = new QPushButton("Edit", page);
    editBtn->setObjectName("secondaryBtn");
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::editSelectedPatient);

    QPushButton* detailsBtn = new QPushButton("View Details", page);
    detailsBtn->setObjectName("secondaryBtn");
    connect(detailsBtn, &QPushButton::clicked, this, &MainWindow::viewSelectedPatientDetails);

    QPushButton* reassignBtn = new QPushButton("Reassign Doctor", page);
    reassignBtn->setObjectName("secondaryBtn");
    connect(reassignBtn, &QPushButton::clicked, this, &MainWindow::reassignSelectedPatientDoctor);

    QPushButton* delBtn = new QPushButton("Delete", page);
    delBtn->setObjectName("dangerBtn");
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::deleteSelectedPatient);

    QPushButton* csvBtn = new QPushButton("Export CSV", page);
    csvBtn->setObjectName("secondaryBtn");
    connect(csvBtn, &QPushButton::clicked, this, &MainWindow::exportPatientsCSV);

    toolsRow->addWidget(patientSearchInput, 2);
    toolsRow->addWidget(editBtn);
    toolsRow->addWidget(detailsBtn);
    toolsRow->addWidget(reassignBtn);
    toolsRow->addWidget(delBtn);
    toolsRow->addWidget(csvBtn);
    lay->addLayout(toolsRow);

    patientsTable = new QTableWidget(0, 8, page);
    patientsTable->setHorizontalHeaderLabels({"Patient ID", "Name", "Age", "Priority", "Doctor", "Nurse", "Date & Time", "Status"});
    patientsTable->horizontalHeader()->setStretchLastSection(true);
    patientsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    patientsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    patientsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(patientsTable);

    return page;
}

QWidget* MainWindow::buildQueuePage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Triage Queue (Priority Queue)", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    queueDoctorFilter = new QComboBox(page);
    connect(queueDoctorFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::refreshAll);
    lay->addWidget(queueDoctorFilter);

    queueTable = new QTableWidget(0, 7, page);
    queueTable->setHorizontalHeaderLabels({"Queue #", "Patient ID", "Patient", "Priority", "Doctor", "Arrival", "Update Status"});
    queueTable->horizontalHeader()->setStretchLastSection(true);
    lay->addWidget(queueTable);

    return page;
}

QWidget* MainWindow::buildDoctorsPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Doctors", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    QWidget* card = new QWidget(page);
    card->setObjectName("card");
    QHBoxLayout* fLay = new QHBoxLayout(card);
    fLay->setContentsMargins(12, 12, 12, 12);

    docNameInput = new QLineEdit(card);
    docNameInput->setPlaceholderText("Doctor name *");

    docSpecBox = new QComboBox(card);
    docSpecBox->addItems({"Emergency Medicine", "Cardiology", "Internal Medicine", "Pediatrics", "Orthopedics", "Neurology", "General Surgery"});

    docAvailBox = new QComboBox(card);
    docAvailBox->addItems({"Available", "Busy", "Off duty"});

    QPushButton* addBtn = new QPushButton("+ Add Doctor", card);
    addBtn->setObjectName("primaryBtn");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addDoctor);

    QPushButton* viewBtn = new QPushButton("Assigned Patients", card);
    viewBtn->setObjectName("secondaryBtn");
    connect(viewBtn, &QPushButton::clicked, this, &MainWindow::viewDoctorPatients);

    QPushButton* delBtn = new QPushButton("Delete Selected", card);
    delBtn->setObjectName("dangerBtn");
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::deleteDoctor);

    fLay->addWidget(docNameInput, 2);
    fLay->addWidget(docSpecBox, 2);
    fLay->addWidget(docAvailBox, 1);
    fLay->addWidget(addBtn);
    fLay->addWidget(viewBtn);
    fLay->addWidget(delBtn);
    lay->addWidget(card);

    QHBoxLayout* filterLay = new QHBoxLayout();
    docFilterSpecBox = new QComboBox(page);
    docFilterSpecBox->addItems({"All Specialties", "Emergency Medicine", "Cardiology", "Internal Medicine", "Pediatrics", "Orthopedics", "Neurology", "General Surgery"});
    connect(docFilterSpecBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::refreshAll);

    docFilterAvailBox = new QComboBox(page);
    docFilterAvailBox->addItems({"All Availability", "Available", "Busy", "Off duty"});
    connect(docFilterAvailBox, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::refreshAll);

    filterLay->addWidget(docFilterSpecBox);
    filterLay->addWidget(docFilterAvailBox);
    lay->addLayout(filterLay);

    doctorsTable = new QTableWidget(0, 4, page);
    doctorsTable->setHorizontalHeaderLabels({"Doctor", "Specialty", "Availability", "Active Cases"});
    doctorsTable->horizontalHeader()->setStretchLastSection(true);
    doctorsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    doctorsTable->setSelectionMode(QAbstractItemView::SingleSelection);
    doctorsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(doctorsTable);

    return page;
}

QWidget* MainWindow::buildNursesPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Nurses", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    QWidget* card = new QWidget(page);
    card->setObjectName("card");
    QHBoxLayout* fLay = new QHBoxLayout(card);
    fLay->setContentsMargins(12, 12, 12, 12);

    nurseNameInput = new QLineEdit(card);
    nurseNameInput->setPlaceholderText("Nurse name *");

    nurseSpecBox = new QComboBox(card);
    nurseSpecBox->addItems({"Emergency Medicine", "Cardiology", "Internal Medicine", "Pediatrics", "Orthopedics", "Neurology", "General Surgery"});

    nurseShiftBox = new QComboBox(card);
    nurseShiftBox->addItems({"Morning", "Evening", "Night"});

    nurseAvailBox = new QComboBox(card);
    nurseAvailBox->addItems({"Available", "Busy", "Off duty"});

    QPushButton* addBtn = new QPushButton("+ Add Nurse", card);
    addBtn->setObjectName("primaryBtn");
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::addNurse);

    QPushButton* delBtn = new QPushButton("Delete Selected", card);
    delBtn->setObjectName("dangerBtn");
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::deleteNurse);

    fLay->addWidget(nurseNameInput, 2);
    fLay->addWidget(nurseSpecBox, 2);
    fLay->addWidget(nurseShiftBox, 1);
    fLay->addWidget(nurseAvailBox, 1);
    fLay->addWidget(addBtn);
    fLay->addWidget(delBtn);
    lay->addWidget(card);

    nursesTable = new QTableWidget(0, 5, page);
    nursesTable->setHorizontalHeaderLabels({"Nurse", "Department", "Shift", "Availability", "Assigned Patients"});
    nursesTable->horizontalHeader()->setStretchLastSection(true);
    nursesTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    nursesTable->setSelectionMode(QAbstractItemView::SingleSelection);
    nursesTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(nursesTable);

    return page;
}

QWidget* MainWindow::buildDepartmentsPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Departments", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    deptTable = new QTableWidget(0, 4, page);
    deptTable->setHorizontalHeaderLabels({"Department", "Doctors", "Nurses", "Active Patients"});
    deptTable->horizontalHeader()->setStretchLastSection(true);
    deptTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(deptTable);

    return page;
}

QWidget* MainWindow::buildCompletedPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QLabel* h1 = new QLabel("Completed Cases (Linked List)", page);
    h1->setObjectName("pageTitle");
    lay->addWidget(h1);

    completedTable = new QTableWidget(0, 5, page);
    completedTable->setHorizontalHeaderLabels({"Patient ID", "Patient", "Age", "Priority", "Doctor"});
    completedTable->horizontalHeader()->setStretchLastSection(true);
    completedTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    lay->addWidget(completedTable);

    return page;
}

QWidget* MainWindow::buildReportsPage() {
    QWidget* page = new QWidget(this);
    QVBoxLayout* lay = new QVBoxLayout(page);
    lay->setContentsMargins(24, 20, 24, 20);
    lay->setSpacing(12);

    QHBoxLayout* headRow = new QHBoxLayout();
    QLabel* h1 = new QLabel("Daily Hospital Reports", page);
    h1->setObjectName("pageTitle");

    QPushButton* printBtn = new QPushButton("Save Report (.txt)", page);
    printBtn->setObjectName("primaryBtn");
    connect(printBtn, &QPushButton::clicked, this, &MainWindow::printReport);

    headRow->addWidget(h1);
    headRow->addStretch();
    headRow->addWidget(printBtn);
    lay->addLayout(headRow);

    reportView = new QTextEdit(page);
    reportView->setReadOnly(true);
    lay->addWidget(reportView);

    return page;
}

void MainWindow::addPatient() {
    QString name = patientNameInput->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter patient name.");
        return;
    }
    if (doctors.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please add a doctor first.");
        return;
    }

    int docId = patientDoctorBox->currentData().toInt();
    int nurseId = patientNurseBox->currentData().toInt();
    QString prio = patientPriorityBox->currentText();

    Patient p;
    p.id = nextId++;
    p.patientCode = "PAT-" + QString::number(patientAutoCounter++);
    p.name = name;
    p.age = patientAgeInput->value();
    p.priority = prio;
    p.priorityRank = rankFromPriority(prio);
    p.doctorId = docId;
    p.nurseId = nurseId;
    p.status = "Waiting";
    p.dateRegistered = QDate::currentDate().toString("yyyy-MM-dd");
    p.arrival = QTime::currentTime().toString("hh:mm");
    p.note = patientNoteInput->text().trimmed();
    p.arrivalSeq = seqCounter++;

    patients.append(p);
    checkInQueue.enqueue(p);
    actionHistory.push("Added patient: " + p.patientCode + " (" + p.name + ")");

    patientNameInput->clear();
    patientNoteInput->clear();
    refreshAll();
    QMessageBox::information(this, "Success", "Patient registered with ID: " + p.patientCode);
}

void MainWindow::editSelectedPatient() {
    int pid = selectedPatientIdFromTable();
    if (pid == -1) {
        QMessageBox::warning(this, "Select Patient", "Please select a patient from the table first.");
        return;
    }
    int idx = findPatientIndexById(pid);
    if (idx < 0) return;

    Patient& p = patients[idx];

    QDialog dlg(this);
    dlg.setWindowTitle("Edit Patient - " + p.patientCode);
    QFormLayout form(&dlg);

    QLineEdit nameEdit(p.name, &dlg);
    QSpinBox ageEdit(&dlg);
    ageEdit.setRange(0, 120);
    ageEdit.setValue(p.age);

    QComboBox prioEdit(&dlg);
    prioEdit.addItems({"Normal", "Urgent", "Critical"});
    prioEdit.setCurrentText(p.priority);

    QComboBox docEdit(&dlg);
    for (const Doctor& d : doctors) {
        docEdit.addItem(d.name + " (" + d.specialty + ")", d.id);
    }
    int dIdx = docEdit.findData(p.doctorId);
    if (dIdx >= 0) docEdit.setCurrentIndex(dIdx);

    QComboBox nurseEdit(&dlg);
    nurseEdit.addItem("No Nurse", -1);
    for (const Nurse& n : nurses) {
        nurseEdit.addItem(n.name + " (" + n.shift + ")", n.id);
    }
    int nIdx = nurseEdit.findData(p.nurseId);
    if (nIdx >= 0) nurseEdit.setCurrentIndex(nIdx);

    QLineEdit noteEdit(p.note, &dlg);

    form.addRow("Name:", &nameEdit);
    form.addRow("Age:", &ageEdit);
    form.addRow("Priority:", &prioEdit);
    form.addRow("Doctor:", &docEdit);
    form.addRow("Nurse:", &nurseEdit);
    form.addRow("Note:", &noteEdit);

    QDialogButtonBox btns(QDialogButtonBox::Save | QDialogButtonBox::Cancel, &dlg);
    form.addRow(&btns);
    connect(&btns, &QDialogButtonBox::accepted, &dlg, &QDialog::accept);
    connect(&btns, &QDialogButtonBox::rejected, &dlg, &QDialog::reject);

    if (dlg.exec() == QDialog::Accepted) {
        if (nameEdit.text().trimmed().isEmpty()) {
            QMessageBox::warning(this, "Validation Error", "Patient name cannot be empty.");
            return;
        }
        p.name = nameEdit.text().trimmed();
        p.age = ageEdit.value();
        p.priority = prioEdit.currentText();
        p.priorityRank = rankFromPriority(p.priority);
        p.doctorId = docEdit.currentData().toInt();
        p.nurseId = nurseEdit.currentData().toInt();
        p.note = noteEdit.text().trimmed();
        actionHistory.push("Edited patient: " + p.patientCode + " (" + p.name + ")");
        refreshAll();
        QMessageBox::information(this, "Updated", "Patient record updated successfully.");
    }
}

void MainWindow::viewSelectedPatientDetails() {
    int pid = selectedPatientIdFromTable();
    if (pid == -1) {
        QMessageBox::warning(this, "Select Patient", "Please select a patient from the table first.");
        return;
    }
    int idx = findPatientIndexById(pid);
    if (idx < 0) return;

    const Patient& p = patients[idx];
    QString info =
        "Patient ID: " + p.patientCode + "\n" +
        "Full Name: " + p.name + "\n" +
        "Age: " + QString::number(p.age) + "\n" +
        "Priority: " + p.priority + "\n" +
        "Status: " + p.status + "\n" +
        "Assigned Doctor: " + doctorNameById(p.doctorId) + "\n" +
        "Assigned Nurse: " + nurseNameById(p.nurseId) + "\n" +
        "Date Registered: " + p.dateRegistered + "\n" +
        "Arrival Time: " + p.arrival + "\n" +
        "Note: " + (p.note.isEmpty() ? "None" : p.note);

    QMessageBox::information(this, "Patient Details", info);
}

void MainWindow::reassignSelectedPatientDoctor() {
    int pid = selectedPatientIdFromTable();
    if (pid == -1) {
        QMessageBox::warning(this, "Select Patient", "Please select a patient from the table first.");
        return;
    }
    int idx = findPatientIndexById(pid);
    if (idx < 0) return;

    QStringList docNames;
    for (const Doctor& d : doctors) {
        docNames.append(d.name + " (" + d.specialty + ")");
    }
    bool ok = false;
    QString choice = QInputDialog::getItem(this, "Reassign Doctor", "Select new doctor:", docNames, 0, false, &ok);
    if (ok && !choice.isEmpty()) {
        int chosenIndex = docNames.indexOf(choice);
        if (chosenIndex >= 0 && chosenIndex < doctors.size()) {
            patients[idx].doctorId = doctors[chosenIndex].id;
            actionHistory.push("Reassigned doctor for patient: " + patients[idx].patientCode);
            refreshAll();
            QMessageBox::information(this, "Reassigned", "Doctor reassigned successfully.");
        }
    }
}

void MainWindow::deleteSelectedPatient() {
    int pid = selectedPatientIdFromTable();
    if (pid == -1) {
        QMessageBox::warning(this, "Select Patient", "Please select a patient from the table first.");
        return;
    }
    int idx = findPatientIndexById(pid);
    if (idx < 0) return;

    auto reply = QMessageBox::question(this, "Confirm Delete", "Are you sure you want to delete patient " + patients[idx].name + "?");
    if (reply == QMessageBox::Yes) {
        actionHistory.push("Deleted patient: " + patients[idx].patientCode + " (" + patients[idx].name + ")");
        patients.removeAt(idx);
        refreshAll();
    }
}

void MainWindow::exportPatientsCSV() {
    QString path = QFileDialog::getSaveFileName(this, "Export Patients CSV", "careflow_patients.csv", "CSV Files (*.csv)");
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Could not save CSV file.");
        return;
    }

    QTextStream out(&file);
    out << "PatientID,Name,Age,Priority,Doctor,Nurse,Date,Arrival,Status\n";
    for (const Patient& p : patients) {
        out << p.patientCode << ","
            << "\"" << p.name << "\","
            << p.age << ","
            << p.priority << ","
            << "\"" << doctorNameById(p.doctorId) << "\","
            << "\"" << nurseNameById(p.nurseId) << "\","
            << p.dateRegistered << ","
            << p.arrival << ","
            << p.status << "\n";
    }
    file.close();
    QMessageBox::information(this, "Exported", "Patients data exported to CSV successfully.");
}

void MainWindow::addDoctor() {
    QString name = docNameInput->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter doctor name.");
        return;
    }
    doctors.append({nextId++, name, docSpecBox->currentText(), docAvailBox->currentText()});
    actionHistory.push("Added doctor: " + name);
    docNameInput->clear();
    refreshAll();
    QMessageBox::information(this, "Success", "Doctor added successfully.");
}

void MainWindow::deleteDoctor() {
    int row = doctorsTable->currentRow();
    if (row < 0 || row >= displayedDoctorIds.size()) {
        QMessageBox::warning(this, "Select Doctor", "Please select a doctor first.");
        return;
    }
    int docId = displayedDoctorIds[row];
    for (const Patient& p : patients) {
        if (p.doctorId == docId && p.status != "Completed") {
            QMessageBox::warning(this, "Cannot Delete", "This doctor has active patients. Reassign them first.");
            return;
        }
    }
    for (int i = 0; i < doctors.size(); ++i) {
        if (doctors[i].id == docId) {
            actionHistory.push("Deleted doctor: " + doctors[i].name);
            doctors.removeAt(i);
            break;
        }
    }
    refreshAll();
}

void MainWindow::viewDoctorPatients() {
    int row = doctorsTable->currentRow();
    if (row < 0 || row >= displayedDoctorIds.size()) {
        QMessageBox::warning(this, "Select Doctor", "Please select a doctor first.");
        return;
    }
    int docId = displayedDoctorIds[row];
    QStringList lines;
    for (const Patient& p : patients) {
        if (p.doctorId == docId) {
            lines.append(p.patientCode + " - " + p.name + " [" + p.priority + " / " + p.status + "]");
        }
    }
    QString msg = lines.isEmpty() ? "No patients assigned to this doctor yet." : lines.join("\n");
    QMessageBox::information(this, "Assigned Patients - " + doctorNameById(docId), msg);
}

void MainWindow::addNurse() {
    QString name = nurseNameInput->text().trimmed();
    if (name.isEmpty()) {
        QMessageBox::warning(this, "Validation Error", "Please enter nurse name.");
        return;
    }
    nurses.append({nextId++, name, nurseSpecBox->currentText(), nurseShiftBox->currentText(), nurseAvailBox->currentText()});
    actionHistory.push("Added nurse: " + name);
    nurseNameInput->clear();
    refreshAll();
    QMessageBox::information(this, "Success", "Nurse added successfully.");
}

void MainWindow::deleteNurse() {
    int row = nursesTable->currentRow();
    if (row < 0 || row >= nurses.size()) {
        QMessageBox::warning(this, "Select Nurse", "Please select a nurse first.");
        return;
    }
    actionHistory.push("Deleted nurse: " + nurses[row].name);
    nurses.removeAt(row);
    refreshAll();
}

void MainWindow::updatePatientStatus(int patientId, const QString& newStatus) {//link**********************************
    int idx = findPatientIndexById(patientId);
    if (idx >= 0 && patients[idx].status != newStatus) {
        patients[idx].status = newStatus;
        actionHistory.push("Status of " + patients[idx].patientCode + " -> " + newStatus);
        if (newStatus == "Completed") {
            completedHistory.pushFront(patients[idx]);
        }
        refreshAll();
    }
}

QString MainWindow::buildReportText() const {
    int total = patients.size();
    int crit = 0, urg = 0, norm = 0, done = 0;
    for (const Patient& p : patients) {
        if (p.priority == "Critical") crit++;
        else if (p.priority == "Urgent") urg++;
        else norm++;

        if (p.status == "Completed") done++;
    }

    QList<Patient> sortedByAge = insertionSortByAge(patients);

    QString out;
    out += "CAREFLOW HOSPITAL DAILY SUMMARY REPORT\n";
    out += "Date: " + QDate::currentDate().toString("yyyy-MM-dd") + "\n";
    out += "==========================================\n\n";
    out += "1. PATIENT SUMMARY\n";
    out += "- Total Patients Today: " + QString::number(total) + "\n";
    out += "- Critical Cases: " + QString::number(crit) + "\n";
    out += "- Urgent Cases: " + QString::number(urg) + "\n";
    out += "- Normal Cases: " + QString::number(norm) + "\n";
    out += "- Completed Cases: " + QString::number(done) + "\n";
    out += "- Check-in Queue Count (FIFO): " + QString::number(checkInQueue.toList().size()) + "\n\n";

    out += "2. PATIENTS PER DOCTOR\n";
    for (const Doctor& d : doctors) {
        int cnt = 0;
        for (const Patient& p : patients) {
            if (p.doctorId == d.id) cnt++;
        }
        out += "- " + d.name + " (" + d.specialty + "): " + QString::number(cnt) + " patient(s)\n";
    }
    out += "\n3. DEPARTMENT STATISTICS\n";
    QStringList specs;
    for (const Doctor& d : doctors) if (!specs.contains(d.specialty)) specs.append(d.specialty);
    for (const Nurse& n : nurses) if (!specs.contains(n.specialty)) specs.append(n.specialty);

    for (const QString& sp : specs) {
        int dCnt = 0, nCnt = 0, pCnt = 0;
        for (const Doctor& d : doctors) if (d.specialty == sp) dCnt++;
        for (const Nurse& n : nurses) if (n.specialty == sp) nCnt++;
        for (const Patient& p : patients) {
            if (doctorSpecialtyById(p.doctorId) == sp) pCnt++;
        }
        out += "- " + sp + ": " + QString::number(dCnt) + " Doctors, "
               + QString::number(nCnt) + " Nurses, "
               + QString::number(pCnt) + " Patients\n";
    }

    out += "\n4. PATIENTS SORTED BY AGE (INSERTION SORT)\n";
    if (sortedByAge.isEmpty()) {
        out += "- No patients yet.\n";
    } else {
        for (const Patient& p : sortedByAge) {
            out += "- " + p.patientCode + " | " + p.name + " | Age: " + QString::number(p.age) + "\n";
        }
    }

    out += "\n5. RECENT ACTIONS (STACK - LIFO)\n";
    QList<QString> acts = actionHistory.toListTopFirst();
    if (acts.isEmpty()) {
        out += "- No actions recorded yet.\n";
    } else {
        for (int i = 0; i < acts.size() && i < 10; ++i) {
            out += "- " + acts[i] + "\n";
        }
    }

    return out;
}

void MainWindow::printReport() {
    QString path = QFileDialog::getSaveFileName(this, "Save Report", "careflow_report.txt", "Text Files (*.txt)");
    if (path.isEmpty()) return;

    QFile file(path);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Could not save report file.");
        return;
    }

    QTextStream out(&file);
    out << reportView->toPlainText();
    file.close();
    QMessageBox::information(this, "Saved", "Report saved successfully.");
}

void MainWindow::refreshAll() {
    if (!queueDoctorFilter || !patientDoctorBox || !patientNurseBox) return;

    int prevDocFilter = queueDoctorFilter->currentData().toInt();
    int prevPatDoc = patientDoctorBox->currentData().toInt();
    int prevPatNurse = patientNurseBox->currentData().toInt();

    patientDoctorBox->blockSignals(true);
    patientNurseBox->blockSignals(true);
    queueDoctorFilter->blockSignals(true);

    patientDoctorBox->clear();
    queueDoctorFilter->clear();
    queueDoctorFilter->addItem("All doctors", -1);

    for (const Doctor& d : doctors) {
        patientDoctorBox->addItem(d.name + " (" + d.specialty + ")", d.id);
        queueDoctorFilter->addItem(d.name, d.id);
    }

    patientNurseBox->clear();
    patientNurseBox->addItem("No Nurse", -1);
    for (const Nurse& n : nurses) {
        patientNurseBox->addItem(n.name + " (" + n.shift + ")", n.id);
    }

    int idxPat = patientDoctorBox->findData(prevPatDoc);
    if (idxPat >= 0) patientDoctorBox->setCurrentIndex(idxPat);

    int idxN = patientNurseBox->findData(prevPatNurse);
    if (idxN >= 0) patientNurseBox->setCurrentIndex(idxN);

    int idxQ = queueDoctorFilter->findData(prevDocFilter);
    if (idxQ >= 0) queueDoctorFilter->setCurrentIndex(idxQ);

    patientDoctorBox->blockSignals(false);
    patientNurseBox->blockSignals(false);
    queueDoctorFilter->blockSignals(false);

    int waitingCnt = 0, consultCnt = 0, doneCnt = 0, critCnt = 0;
    for (const Patient& p : patients) {
        if (p.status == "Waiting") waitingCnt++;
        else if (p.status == "In Consultation") consultCnt++;
        else if (p.status == "Completed") doneCnt++;

        if (p.priority == "Critical" && p.status != "Completed") critCnt++;
    }

    int availDocs = 0;
    for (const Doctor& d : doctors) if (d.availability == "Available") availDocs++;

    int availNurses = 0;
    for (const Nurse& n : nurses) if (n.availability == "Available") availNurses++;

    statTotalPatients->setText(QString::number(patients.size()));
    statWaiting->setText(QString::number(waitingCnt));
    statConsultation->setText(QString::number(consultCnt));
    statCompleted->setText(QString::number(doneCnt));
    statCritical->setText(QString::number(critCnt));
    statAvailDoctors->setText(QString::number(availDocs));
    statAvailNurses->setText(QString::number(availNurses));

    overviewTable->setRowCount(0);
    for (int i = patients.size() - 1; i >= 0 && overviewTable->rowCount() < 5; --i) {
        int r = overviewTable->rowCount();
        overviewTable->insertRow(r);
        overviewTable->setItem(r, 0, new QTableWidgetItem(patients[i].patientCode));
        overviewTable->setItem(r, 1, new QTableWidgetItem(patients[i].name));
        overviewTable->setItem(r, 2, new QTableWidgetItem(patients[i].priority));
        overviewTable->setItem(r, 3, new QTableWidgetItem(doctorNameById(patients[i].doctorId)));
        overviewTable->setItem(r, 4, new QTableWidgetItem(patients[i].arrival));
    }

    QList<Patient> filteredPatients = linearSearchPatient(patients, patientSearchInput->text());
    patientsTable->setRowCount(0);
    displayedPatientIds.clear();
    for (int i = filteredPatients.size() - 1; i >= 0; --i) {
        const Patient& p = filteredPatients[i];
        int r = patientsTable->rowCount();
        patientsTable->insertRow(r);
        displayedPatientIds.append(p.id);

        patientsTable->setItem(r, 0, new QTableWidgetItem(p.patientCode));
        patientsTable->setItem(r, 1, new QTableWidgetItem(p.name));
        patientsTable->setItem(r, 2, new QTableWidgetItem(QString::number(p.age)));
        patientsTable->setItem(r, 3, new QTableWidgetItem(p.priority));
        patientsTable->setItem(r, 4, new QTableWidgetItem(doctorNameById(p.doctorId)));
        patientsTable->setItem(r, 5, new QTableWidgetItem(nurseNameById(p.nurseId)));
        patientsTable->setItem(r, 6, new QTableWidgetItem(p.dateRegistered + " " + p.arrival));
        patientsTable->setItem(r, 7, new QTableWidgetItem(p.status));
    }

    int selectedDoc = queueDoctorFilter->currentData().toInt();
    TriageQueue pq;
    for (const Patient& p : patients) {
        if (p.status == "Completed") continue;
        if (selectedDoc != -1 && p.doctorId != selectedDoc) continue;
        pq.push(p);
    }

    QList<Patient> ordered = pq.getSortedList();
    queueTable->setRowCount(0);
    for (int i = 0; i < ordered.size(); ++i) {
        const Patient& p = ordered[i];
        int r = queueTable->rowCount();
        queueTable->insertRow(r);
        queueTable->setItem(r, 0, new QTableWidgetItem("#" + QString::number(i + 1)));
        queueTable->setItem(r, 1, new QTableWidgetItem(p.patientCode));
        queueTable->setItem(r, 2, new QTableWidgetItem(p.name));
        queueTable->setItem(r, 3, new QTableWidgetItem(p.priority));
        queueTable->setItem(r, 4, new QTableWidgetItem(doctorNameById(p.doctorId)));
        queueTable->setItem(r, 5, new QTableWidgetItem(p.arrival));

        QComboBox* stBox = new QComboBox(queueTable);
        stBox->addItems({"Waiting", "In Consultation", "Completed"});
        stBox->setCurrentText(p.status);
        int pid = p.id;
        connect(stBox, &QComboBox::currentTextChanged, this, [this, pid](const QString& txt) {
            updatePatientStatus(pid, txt);
        });
        queueTable->setCellWidget(r, 6, stBox);
    }

    QString specFilter = docFilterSpecBox->currentText();
    QString availFilter = docFilterAvailBox->currentText();
    doctorsTable->setRowCount(0);
    displayedDoctorIds.clear();
    for (const Doctor& d : doctors) {
        if (specFilter != "All Specialties" && d.specialty != specFilter) continue;
        if (availFilter != "All Availability" && d.availability != availFilter) continue;

        int activeForDoc = 0;
        for (const Patient& p : patients) {
            if (p.doctorId == d.id && p.status != "Completed") activeForDoc++;
        }
        int r = doctorsTable->rowCount();
        doctorsTable->insertRow(r);
        displayedDoctorIds.append(d.id);

        doctorsTable->setItem(r, 0, new QTableWidgetItem(d.name));
        doctorsTable->setItem(r, 1, new QTableWidgetItem(d.specialty));
        doctorsTable->setItem(r, 2, new QTableWidgetItem(d.availability));
        doctorsTable->setItem(r, 3, new QTableWidgetItem(QString::number(activeForDoc)));
    }

    nursesTable->setRowCount(0);
    for (const Nurse& n : nurses) {
        int assignedCnt = 0;
        for (const Patient& p : patients) {
            if (p.nurseId == n.id && p.status != "Completed") assignedCnt++;
        }
        int r = nursesTable->rowCount();
        nursesTable->insertRow(r);
        nursesTable->setItem(r, 0, new QTableWidgetItem(n.name));
        nursesTable->setItem(r, 1, new QTableWidgetItem(n.specialty));
        nursesTable->setItem(r, 2, new QTableWidgetItem(n.shift));
        nursesTable->setItem(r, 3, new QTableWidgetItem(n.availability));
        nursesTable->setItem(r, 4, new QTableWidgetItem(QString::number(assignedCnt)));
    }

    QStringList specs;
    for (const Doctor& d : doctors) if (!specs.contains(d.specialty)) specs.append(d.specialty);
    for (const Nurse& n : nurses) if (!specs.contains(n.specialty)) specs.append(n.specialty);

    deptTable->setRowCount(0);
    for (const QString& sp : specs) {
        int dCnt = 0, nCnt = 0, pCnt = 0;
        for (const Doctor& d : doctors) if (d.specialty == sp) dCnt++;
        for (const Nurse& n : nurses) if (n.specialty == sp) nCnt++;
        for (const Patient& p : patients) {
            if (p.status != "Completed" && doctorSpecialtyById(p.doctorId) == sp) pCnt++;
        }
        int r = deptTable->rowCount();
        deptTable->insertRow(r);
        deptTable->setItem(r, 0, new QTableWidgetItem(sp));
        deptTable->setItem(r, 1, new QTableWidgetItem(QString::number(dCnt)));
        deptTable->setItem(r, 2, new QTableWidgetItem(QString::number(nCnt)));
        deptTable->setItem(r, 3, new QTableWidgetItem(QString::number(pCnt)));
    }

    QList<Patient> doneList = completedHistory.toList();//linl******************************************
    completedTable->setRowCount(0);
    for (const Patient& p : doneList) {
        int r = completedTable->rowCount();
        completedTable->insertRow(r);
        completedTable->setItem(r, 0, new QTableWidgetItem(p.patientCode));
        completedTable->setItem(r, 1, new QTableWidgetItem(p.name));
        completedTable->setItem(r, 2, new QTableWidgetItem(QString::number(p.age)));
        completedTable->setItem(r, 3, new QTableWidgetItem(p.priority));
        completedTable->setItem(r, 4, new QTableWidgetItem(doctorNameById(p.doctorId)));
    }

    if (reportView) {
        reportView->setPlainText(buildReportText());
    }
}