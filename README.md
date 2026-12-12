# CareFlow — Smart Hospital Management & Triage System

Course project for **Data Structures** (C++17 / Qt 6 Widgets).

A desktop hospital management system: patients, doctors and nurses, a triage
queue, a completed-case archive, a recent-action log and a reporting page, all
in one window with a custom Qt Style Sheet theme.

## Team

**Group G3** · Data Structures · Faculty of Computers & Information Technology · academic year 2026/2027

| # | Name | University number |
| --- | --- | --- |
| 1 | Ahmed Elsayed Abdo | 25030402 |
| 2 | Malak Mohamed Elsayed | 25030549 |
| 3 | Dalia Medhat Mostafa | 25030280 |
| 4 | Shahd Hamdy Shoiab | 25030278 |
| 5 | Engy Amir Monir | 25030311 |

Supervisor: **Dr. Shaimaa Ayman**
Teaching assistants: **Eng. Mohamed Khaled**, **Eng. Mohamed Saied**

## Requirements

- Qt 6.2 or newer (Qt 6.5 LTS and 6.8 are both fine), **Widgets** module only
- A C++17 compiler (MinGW 11+, MSVC 2019+, or GCC 11+ / Clang 13+ on macOS and Linux)
- Qt Creator (recommended) or qmake from the command line

No third-party libraries are used. Everything is the C++ standard library plus Qt.

## How to run

**Qt Creator**

1. Open `untitled.pro` (`File > Open File or Project`).
2. Choose a Desktop kit when prompted, then press **Run** (Ctrl+R / Cmd+R).

**Command line**

```
qmake untitled.pro
make            # or mingw32-make / nmake / jom on Windows
./untitled      # untitled.exe on Windows
```

The project file does not set `TARGET`, so qmake names the binary after the
project file: `untitled`. Renaming the file to `careflow.pro` renames the binary
to `careflow`; nothing else has to change.

## Signing in

The app starts on a login page with five accounts, all using the same password:

| Username | Password |
| --- | --- |
| `user1` ... `user5` | `1234` |

The register is seeded on first launch with three doctors and two nurses, so the
tables, the triage queue and the reports have data to show immediately.

## What is in the folder

| File | Contents |
| --- | --- |
| `main.cpp` | Entry point: creates the application, loads the style sheet from the resource file, shows the main window |
| `mainwindow.h` | The window class: the eight stacked pages, the record structs and the store members |
| `mainwindow.cpp` | All eight pages, the login flow, the tables, the forms and the report writer |
| `structures.h` | The data structures: singly linked list, priority queue (sorted dynamic array), stack, queue, and the sort and search functions |
| `style.qss` | The Qt Style Sheet theme (208 lines) |
| `resources.qrc` | Resource bundle: the style sheet and the two images |
| `logoo.png`, `backlogin.jpeg` | Logo and login background |
| `CareFlow_Project_Report.pdf` | The project report: design, data structures, algorithms, complexity, tests, screenshots |
| `CareFlow_Presentation.pdf` | The presentation slides (`.pptx` included for editing) |
| `GitHub_Repository_Link.txt` | The public repository link |

The build folder, compiled binaries and editor/OS metadata are not included.

## The pages

The sidebar switches between eight pages, in this fixed order:

| # | Page | What it does |
| --- | --- | --- |
| 0 | Overview | Counts, occupancy and the recent-action log |
| 1 | Patients | The patient table, add / edit / delete, status changes |
| 2 | Doctors | The doctor table and the add / delete forms |
| 3 | Nurses | The nurse table and the add / delete forms |
| 4 | Triage Queue | Patients ordered by priority, then arrival |
| 5 | Completed | The archive of completed cases (a singly linked list) |
| 6 | Search | Filter by name, code or priority |
| 7 | Reports | Counts, the age-sorted list, and saving the report as a text file |

## Data structures

| Structure | Where it is used |
| --- | --- |
| Singly linked list | The completed-case archive: push at the front, walk, clear |
| Priority queue (sorted dynamic array) | The triage queue: ordered insert, ordered view. The proposal specified a binary heap; the code uses a sorted array, which keeps the display ordered at the cost of an O(n) insert. Section 4.2 of the report compares the two. |
| Stack (LIFO) | The recent-action log |
| Queue (FIFO) | Registration order |
| Dynamic arrays (`QList`) | The patient, doctor and nurse stores |

Sorting is an insertion sort over a copy, used for the age-sorted report. Search
is a linear scan over the filtered store. Both are written out by hand in
`structures.h` rather than taken from the standard library, so the mechanics are
visible in the code.

## Notes on the current build

What the build covers today, and where the next version would go further. Section 7 of the
report gives the expected output of every test case, and section 9 lists the plans.

- **One session.** The register, the archive and the action log are held in memory, so the
  application starts fresh each time it is opened. Persistence is the first item on the
  next-version list.
- **One staff login.** The five accounts share a password and carry no roles. Per-role access,
  with patients and doctors each seeing their own records, is planned for the next version.
- **A full redraw after every change.** The window redraws all eight pages together, which keeps
  the pages consistent by construction. Section 6 of the report gives the cost, and incremental
  refresh is on the next-version list.
- **Archiving copies the case.** A completed case is stored as it stood when it was archived, so
  the Completed table reads without touching the patient register. One entry per case, removed
  when its patient is deleted, is on the next-version list.
- **CSV export writes the visible table as it stands.** Fields are quoted, and a name containing
  a quote character is the one case to check when the file is opened in another program.

## Screenshots

Nine screenshots of the running application are in the report as Figures 3 to 11:
login, Patients, the dashboard overview, the triage queue, Doctors, Nurses,
Departments, Completed cases and the daily hospital report.
