#ifndef STRUCTURES_H
#define STRUCTURES_H

#include <QString>
#include <QList>

struct Doctor {
    int id;
    QString name;
    QString specialty;
    QString availability;
};

struct Nurse {
    int id;
    QString name;
    QString specialty;
    QString shift;
    QString availability;
};

struct Patient {
    int id;
    QString patientCode;
    QString name;
    int age;
    QString priority;
    int priorityRank;
    int doctorId;
    int nurseId;
    QString status;
    QString dateRegistered;
    QString arrival;
    QString note;
    long long arrivalSeq;
};

struct CompletedNode {
    Patient data;
    CompletedNode* next;
};

class CompletedList {
private:
    CompletedNode* head;

public:
    CompletedList() {
        head = nullptr;
    }

    void pushFront(const Patient& p) {
        CompletedNode* node = new CompletedNode();
        node->data = p;
        node->next = head;
        head = node;
    }

    QList<Patient> toList() const {
        QList<Patient> res;
        CompletedNode* cur = head;
        while (cur != nullptr) {
            res.append(cur->data);
            cur = cur->next;
        }
        return res;
    }

    void clear() {
        while (head != nullptr) {
            CompletedNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    ~CompletedList() {
        clear();
    }
};

class TriageQueue {
private:
    QList<Patient> list;

    bool higherPriority(const Patient& a, const Patient& b) const {
        if (a.priorityRank != b.priorityRank) {
            return a.priorityRank < b.priorityRank;
        }
        return a.arrivalSeq < b.arrivalSeq;
    }

public:
    // إضافة المريض في مكانه المناسب حسب الأولوية
    void push(const Patient& p) {
        int i = 0;
        while (i < list.size() && !higherPriority(p, list[i])) {
            i++;
        }
        list.insert(i, p);
    }

    bool isEmpty() const {
        return list.isEmpty();
    }

    // إخراج المريض صاحب أعلى أولوية (أول عنصر)
    Patient pop() {
        Patient top = list.first();
        list.removeFirst();
        return top;
    }

    // إرجاع القائمة مرتبة جاهزة للعرض
    QList<Patient> getSortedList() const {
        return list;
    }
};

// Stack (LIFO) لتسجيل آخر العمليات في النظام
class ActionStack {
private:
    QList<QString> items;

public:
    void push(const QString& action) {
        items.append(action);
    }

    bool isEmpty() const {
        return items.isEmpty();
    }

    QString top() const {
        if (items.isEmpty()) return "";
        return items.last();
    }

    // QString pop() {
    //     if (items.isEmpty()) return "";
    //     QString val = items.last();
    //     items.removeLast();
    //     return val;
    // }

    QList<QString> toListTopFirst() const {
        QList<QString> res;
        for (int i = items.size() - 1; i >= 0; --i) {
            res.append(items[i]);
        }
        return res;
    }
};

// Queue (FIFO) لطابور تسجيل الدخول العادي للمرضى
class CheckInQueue {
private:
    QList<Patient> q;

public:
    void enqueue(const Patient& p) {
        q.append(p);
    }

    bool isEmpty() const {
        return q.isEmpty();
    }

    Patient dequeue() {
        Patient first = q.first();
        q.removeFirst();
        return first;
    }

    QList<Patient> toList() const {
        return q;
    }
};

// Sorting Algorithm: Insertion Sort لترتيب المرضى حسب العمر
inline QList<Patient> insertionSortByAge(const QList<Patient>& list) {
    QList<Patient> arr = list;
    for (int i = 1; i < arr.size(); ++i) {
        Patient key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j].age > key.age) {
            arr[j + 1] = arr[j];
            --j;
        }
        arr[j + 1] = key;
    }
    return arr;
}

// Searching Algorithm 1: Linear Search بالاسم أو الكود أو الأولوية
inline QList<Patient> linearSearchPatient(const QList<Patient>& list, const QString& query) {
    QList<Patient> matches;
    QString q = query.trimmed().toLower();
    if (q.isEmpty()) return list;

    for (int i = 0; i < list.size(); ++i) {
        if (list[i].name.toLower().contains(q) ||
            list[i].patientCode.toLower().contains(q) ||
            list[i].priority.toLower().contains(q)) {
            matches.append(list[i]);
        }
    }
    return matches;
}

// Searching Algorithm 2: Binary Search حسب id بعد ترتيب القائمة تصاعدياً
inline int binarySearchPatientById(QList<Patient> sortedById, int targetId) {
    for (int i = 1; i < sortedById.size(); ++i) {
        Patient key = sortedById[i];
        int j = i - 1;
        while (j >= 0 && sortedById[j].id > key.id) {
            sortedById[j + 1] = sortedById[j];
            --j;
        }
        sortedById[j + 1] = key;
    }

    int left = 0;
    int right = sortedById.size() - 1;
    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (sortedById[mid].id == targetId) {
            return mid;
        } else if (sortedById[mid].id < targetId) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }
    return -1;
}

#endif // STRUCTURES_H