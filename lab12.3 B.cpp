#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>

using namespace std;

enum Specialty {
    KN,
    INF,
    MEN,
    FINF,
    TN
};

union ThirdGrade {
    int programming;
    int numerical;
    int pedagogy;
};

struct Student {
    char surname[50];
    int course;
    Specialty spec;
    int physics;
    int math;
    ThirdGrade third;
};

Specialty readSpecialty() {
    int x;
    while (true) {
        cout << "Specialty:\n"
            << "0 - Computer Science\n"
            << "1 - Informatics\n"
            << "2 - Math and Economics\n"
            << "3 - Physics and Informatics\n"
            << "4 - Labor Training\n"
            << "Your choice: ";
        cin >> x;
        if (x >= 0 && x <= 4) return Specialty(x);
        cout << "Invalid choice. Try again.\n";
    }
}

string specToStr(Specialty s) {
    switch (s) {
    case KN: return "Computer Science";
    case INF: return "Informatics";
    case MEN: return "Math and Economics";
    case FINF: return "Physics and Informatics";
    case TN: return "Labor Training";
    }
    return "";
}

void createFile(const char* filename) {
    ofstream f(filename, ios::binary);
    if (!f) {
        cout << "File open error!\n";
        return;
    }

    int n;
    cout << "Number of students: ";
    cin >> n;

    for (int i = 0; i < n; i++) {
        Student st;
        cout << "\nStudent " << i + 1 << endl;

        cout << "Surname: ";
        cin >> st.surname;

        cout << "Course (1-4): ";
        cin >> st.course;

        st.spec = readSpecialty();

        cout << "Physics grade: ";
        cin >> st.physics;

        cout << "Math grade: ";
        cin >> st.math;

        if (st.spec == KN) {
            cout << "Programming grade: ";
            cin >> st.third.programming;
        }
        else if (st.spec == INF) {
            cout << "Numerical methods grade: ";
            cin >> st.third.numerical;
        }
        else {
            cout << "Pedagogy grade: ";
            cin >> st.third.pedagogy;
        }

        f.write((char*)&st, sizeof(Student));
    }

    cout << "\nFile created.\n";
}

void printFile(const char* filename) {
    ifstream f(filename, ios::binary);
    if (!f) {
        cout << "File open error!\n";
        return;
    }

    cout << left << setw(5) << "No"
        << setw(15) << "Surname"
        << setw(7) << "Course"
        << setw(25) << "Specialty"
        << setw(8) << "Phys"
        << setw(8) << "Math"
        << setw(8) << "Prog"
        << setw(8) << "Num"
        << setw(8) << "Ped"
        << endl;

    cout << string(98, '-') << endl;

    Student st;
    int i = 1;
    while (f.read((char*)&st, sizeof(Student))) {

        cout << left << setw(5) << i++
            << setw(15) << st.surname
            << setw(7) << st.course
            << setw(25) << specToStr(st.spec)
            << setw(8) << st.physics
            << setw(8) << st.math;

        if (st.spec == KN)
            cout << setw(8) << st.third.programming << setw(8) << "" << setw(8) << "";
        else if (st.spec == INF)
            cout << setw(8) << "" << setw(8) << st.third.numerical << setw(8) << "";
        else
            cout << setw(8) << "" << setw(8) << "" << setw(8) << st.third.pedagogy;

        cout << endl;
    }
}

bool cmpStudents(const Student& a, const Student& b) {
    if (a.course != b.course) return a.course < b.course;
    int s = strcmp(a.surname, b.surname);
    if (s != 0) return s < 0;
    return a.spec < b.spec;
}

void physicalSort(const char* filename) {
    fstream f(filename, ios::in | ios::out | ios::binary);

    if (!f) {
        cout << "File open error!\n";
        return;
    }

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            Student a, b;

            f.seekg(j * sizeof(Student));
            f.read((char*)&a, sizeof(Student));

            f.seekg((j + 1) * sizeof(Student));
            f.read((char*)&b, sizeof(Student));

            if (!cmpStudents(a, b)) {
                f.seekp(j * sizeof(Student));
                f.write((char*)&b, sizeof(Student));

                f.seekp((j + 1) * sizeof(Student));
                f.write((char*)&a, sizeof(Student));
            }
        }
    }

    cout << "File sorted physically.\n";
}

struct IndexRec {
    int pos;
    Student key;
};

void buildIndexFile(const char* datafile, const char* indexfile) {
    ifstream f(datafile, ios::binary);

    if (!f) {
        cout << "File open error!\n";
        return;
    }

    ofstream idx(indexfile, ios::binary);

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);
    f.seekg(0);

    IndexRec* arr = new IndexRec[n];

    for (int i = 0; i < n; i++) {
        arr[i].pos = i;
        f.read((char*)&arr[i].key, sizeof(Student));
    }

    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++)
            if (!cmpStudents(arr[j].key, arr[j + 1].key))
                swap(arr[j], arr[j + 1]);

    idx.write((char*)arr, n * sizeof(IndexRec));

    delete[] arr;

    cout << "Index file created.\n";
}

bool binarySearch(const char* filename, const char* surname, int course, Specialty spec) {
    ifstream f(filename, ios::binary);

    if (!f) { cout << "File open error!\n"; return false; }

    f.seekg(0, ios::end);
    int n = f.tellg() / sizeof(Student);

    int L = 0, R = n - 1;
    while (L <= R) {
        int mid = (L + R) / 2;
        Student st;

        f.seekg(mid * sizeof(Student));
        f.read((char*)&st, sizeof(Student));

        Student key;
        strcpy_s(key.surname, sizeof(key.surname), surname);
        key.course = course;
        key.spec = spec;

        if (strcmp(st.surname, surname) == 0 && st.course == course && st.spec == spec)
            return true;

        if (cmpStudents(st, key))
            L = mid + 1;
        else
            R = mid - 1;
    }
    return false;
}

int main() {
    string filename;

    cout << "Enter student file name: ";
    cin >> filename;

    int choice;

    do {
        cout << "\n1. Create file\n"
            << "2. Print file\n"
            << "3. Physical sort\n"
            << "4. Create index file\n"
            << "5. Binary search\n"
            << "0. Exit\n"
            << "Your choice: ";

        cin >> choice;

        if (choice == 1) createFile(filename.c_str());
        else if (choice == 2) printFile(filename.c_str());
        else if (choice == 3) physicalSort(filename.c_str());
        else if (choice == 4) buildIndexFile(filename.c_str(), "index.dat");
        else if (choice == 5) {
            char s[50];
            int c;
            cout << "Surname: ";
            cin >> s;
            cout << "Course: ";
            cin >> c;
            Specialty sp = readSpecialty();

            if (binarySearch(filename.c_str(), s, c, sp))
                cout << "\nFound.\n";
            else
                cout << "\nNot found.\n";
        }

    } while (choice != 0);

    return 0;
}