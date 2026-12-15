#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>

using namespace std;

// Structure ផ្ទុកទិន្នន័យបុគ្គលិក
struct Employee {
    int id;
    string name;
    string gender;
    string position;
    double salary;
};

// អាន Email និង Password របស់ Admin ពី File admin.txt (បើមិនទាន់មាន នឹងប្រើ Default)
void loadAdminAccount(string &validEmail, string &validPass) {
    ifstream file("admin.txt");
    if (file) {
        file >> validEmail >> validPass;
        file.close();
    } else {
        validEmail = "admin@gmail.com";
        validPass = "12345";
    }
}

// រក្សាទុក Email និង Password ថ្មីរបស់ Admin ចូល File admin.txt
void saveAdminAccount(const string &validEmail, const string &validPass) {
    ofstream file("admin.txt");
    file << validEmail << endl;
    file << validPass << endl;
    file.close();
}

// Function សម្រាប់ Admin Login
bool loginAdmin(const string &validEmail, const string &validPass) {
    string email, password;

    cout << "==============================\n";
    cout << "         ADMIN LOGIN          \n";
    cout << "==============================\n";

    while (true) {
        cout << "Enter Email    : ";
        cin >> email;
        cout << "Enter Password : ";
        cin >> password;

        if (email == validEmail && password == validPass) {
            cout << "\n>> Login Success! Welcome Admin.\n";
            return true;
        } else {
            cout << ">> Wrong Email or Password! Try again.\n\n";
        }
    }
}

// Function ប្តូរ Email និង Password របស់ Admin ហើយ Save ចូល File
void changeAdminAccount(string &validEmail, string &validPass) {
    string currentPass, newEmail, newPass;

    cout << "\n--- Change Admin Email & Password ---\n";
    cout << "Enter Current Password : ";
    cin >> currentPass;

    if (currentPass != validPass) {
        cout << ">> Incorrect current password! Cannot change.\n";
        return;
    }

    cout << "Enter New Email        : ";
    cin >> newEmail;
    cout << "Enter New Password     : ";
    cin >> newPass;

    validEmail = newEmail;
    validPass = newPass;
    saveAdminAccount(validEmail, validPass); // រក្សាទុកចូល File admin.txt
    cout << ">> Admin email and password updated & saved permanently!\n";
}

// 1. Input បុគ្គលិកម្នាក់
void inputOne(Employee &e) {
    cout << "Enter ID       : ";
    cin >> e.id;
    cin.ignore();
    cout << "Enter Name     : ";
    getline(cin, e.name);
    cout << "Enter Gender   : ";
    getline(cin, e.gender);
    cout << "Enter Position : ";
    getline(cin, e.position);
    cout << "Enter Salary   : ";
    cin >> e.salary;
}

// 2. Output បុគ្គលិកទាំងអស់
void outputAll(Employee emp[], int n) {
    if (n == 0) {
        cout << ">> No employee data!\n";
        return;
    }

    cout << "\n-----------------------------------------------------------------\n";
    cout << left << setw(8)  << "ID"
         << setw(20) << "Name"
         << setw(10) << "Gender"
         << setw(15) << "Position"
         << setw(10) << "Salary" << endl;
    cout << "-----------------------------------------------------------------\n";

    for (int i = 0; i < n; i++) {
        cout << left << setw(8)  << emp[i].id
             << setw(20) << emp[i].name
             << setw(10) << emp[i].gender
             << setw(15) << emp[i].position
             << "$" << fixed << setprecision(2) << emp[i].salary << endl;
    }
    cout << "-----------------------------------------------------------------\n";
}

// 3. Write File
void writeFile(Employee emp[], int n) {
    ofstream file("employee.txt");
    file << n << endl;
    for (int i = 0; i < n; i++) {
        file << emp[i].id << endl;
        file << emp[i].name << endl;
        file << emp[i].gender << endl;
        file << emp[i].position << endl;
        file << emp[i].salary << endl;
    }
    file.close();
    cout << ">> Saved to employee.txt successfully!\n";
}

// 4. Read File
void readFile(Employee emp[], int &n) {
    ifstream file("employee.txt");
    if (!file) {
        cout << ">> File employee.txt not found!\n";
        return;
    }

    file >> n;
    for (int i = 0; i < n; i++) {
        file >> emp[i].id;
        file.ignore();
        getline(file, emp[i].name);
        getline(file, emp[i].gender);
        getline(file, emp[i].position);
        file >> emp[i].salary;
    }
    file.close();
    cout << ">> Loaded " << n << " employee(s) from file!\n";
}

// 5. Sort តាម ID
void sortById(Employee emp[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (emp[i].id > emp[j].id) {
                Employee temp = emp[i];
                emp[i] = emp[j];
                emp[j] = temp;
            }
        }
    }
    cout << ">> Sorted by ID successfully!\n";
}

// 6. Search តាម ID
void searchById(Employee emp[], int n) {
    int id;
    cout << "Enter ID to search: ";
    cin >> id;

    for (int i = 0; i < n; i++) {
        if (emp[i].id == id) {
            cout << ">> Found: " << emp[i].name
                 << " | Gender: " << emp[i].gender
                 << " | Position: " << emp[i].position
                 << " | Salary: $" << emp[i].salary << endl;
            return;
        }
    }
    cout << ">> ID not found!\n";
}

// 7. Insert បុគ្គលិកថ្មី
void insertEmployee(Employee emp[], int &n) {
    cout << "\n--- Insert Employee ---\n";
    inputOne(emp[n]);
    n++;
    cout << ">> Inserted successfully!\n";
}

// 8. Update បុគ្គលិកតាម ID
void updateEmployee(Employee emp[], int n) {
    int id;
    cout << "Enter ID to update: ";
    cin >> id;

    for (int i = 0; i < n; i++) {
        if (emp[i].id == id) {
            cout << "--- Enter New Data ---\n";
            inputOne(emp[i]);
            cout << ">> Updated successfully!\n";
            return;
        }
    }
    cout << ">> ID not found!\n";
}

// 9. Delete បុគ្គលិកតាម ID
void deleteEmployee(Employee emp[], int &n) {
    int id;
    cout << "Enter ID to delete: ";
    cin >> id;

    for (int i = 0; i < n; i++) {
        if (emp[i].id == id) {
            for (int j = i; j < n - 1; j++) {
                emp[j] = emp[j + 1];
            }
            n--;
            cout << ">> Deleted successfully!\n";
            return;
        }
    }
    cout << ">> ID not found!\n";
}

// Function បង្ហាញ Option (Menu)
void showMenu() {
    cout << "\n==============================\n";
    cout << "      EMPLOYEE MANAGEMENT     \n";
    cout << "==============================\n";
    cout << "1. Input\n";
    cout << "2. Output\n";
    cout << "3. Write File\n";
    cout << "4. Read File\n";
    cout << "5. Sort by ID\n";
    cout << "6. Search by ID\n";
    cout << "7. Insert\n";
    cout << "8. Update\n";
    cout << "9. Delete\n";
    cout << "10. Change Admin Email & Pass\n";
    cout << "0. Exit\n";
    cout << "Choose option: ";
}

int main() {
    string adminEmail, adminPass;

    // ជំហានទី ១៖ អាន Email/Pass ពី admin.txt មុនពេល Login
    loadAdminAccount(adminEmail, adminPass);

    // ជំហានទី ២៖ Admin Login ជាមុនសិន
    loginAdmin(adminEmail, adminPass);

    Employee emp[100];
    int n = 0;
    int option;

    // ជំហានទី ៣៖ បន្ទាប់ពី Login ជាប់ ទើបបង្ហាញ Option
    do {
        showMenu();
        cin >> option;

        switch (option) {
            case 1: {
                int count;
                cout << "How many employees? ";
                cin >> count;
                for (int i = 0; i < count; i++) {
                    cout << "\n--- Employee " << (n + 1) << " ---\n";
                    inputOne(emp[n]);
                    n++;
                }
                break;
            }
            case 2:
                outputAll(emp, n);
                break;
            case 3:
                writeFile(emp, n);
                break;
            case 4:
                readFile(emp, n);
                break;
            case 5:
                sortById(emp, n);
                break;
            case 6:
                searchById(emp, n);
                break;
            case 7:
                insertEmployee(emp, n);
                break;
            case 8:
                updateEmployee(emp, n);
                break;
            case 9:
                deleteEmployee(emp, n);
                break;
            case 10:
                changeAdminAccount(adminEmail, adminPass);
                break;
            case 0:
                cout << ">> Exit program!\n";
                break;
            default:
                cout << ">> Invalid option!\n";
        }
    } while (option != 0);

    return 0;
}