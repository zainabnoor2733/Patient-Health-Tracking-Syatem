#include <iostream>
#include <fstream>
#include <string>
#include <cctype>

using namespace std;

// ---------- CONSTANTS ----------
const int MAX_PATIENTS = 100;
const string FILE_NAME = "patients.txt";

// ---------- STRUCT ----------
struct Patient {
    int id;
    string name;
    string gender;
    int age;
    float height;
    float weight;

    int heartRate;
    float temperature;
    int systolicBP;
    int diastolicBP;
    int spo2;

    int steps;
    int calories;
};

// ---------- GLOBAL ----------
Patient patients[MAX_PATIENTS];
int patientCount = 0;
int nextPatientID = 1001;

// ---------- FUNCTION PROTOTYPES ----------
void loadPatientsFromFile();
void savePatientsToFile();

void showMenu();
void addNewPatient();
void viewPatientData();
void checkAlerts();
void checkActivityStatus();

bool isValidText(const string&);
int getValidInt(const string&);
float getValidFloat(const string&);

// ---------- MAIN ----------
int main() {
    loadPatientsFromFile();

    int choice;
    do {
        showMenu();
        cin >> choice;

        switch (choice) {
        case 1:
            addNewPatient();
            break;
        case 2:
            viewPatientData();
            break;
        case 3:
            checkAlerts();
            break;
        case 4:
            checkActivityStatus();
            break;
        case 5:
            savePatientsToFile();
            cout << "Data saved successfully. Exiting...\n";
            break;
        default:
            cout << "Invalid choice! Try again.\n";
        }
    } while (choice != 5);

    return 0;
}

// ---------- LOAD DATA ----------
void loadPatientsFromFile() {
    ifstream file;
    file.open(FILE_NAME.c_str());   // ? OLD compiler friendly

    if (!file.is_open())
        return;

    while (file >> patients[patientCount].id) {
        file.ignore();

        getline(file, patients[patientCount].name);
        getline(file, patients[patientCount].gender);

        file >> patients[patientCount].age;
        file >> patients[patientCount].height;
        file >> patients[patientCount].weight;
        file >> patients[patientCount].steps;
        file >> patients[patientCount].calories;

        file.ignore();

        nextPatientID = patients[patientCount].id + 1;
        patientCount++;
    }

    file.close();
}


// ---------- SAVE DATA ----------
void savePatientsToFile() {
    ofstream file;
    file.open(FILE_NAME.c_str());   // ? OLD compiler friendly

    if (!file.is_open()) {
        cout << "Error opening file for saving data!\n";
        return;
    }

    for (int i = 0; i < patientCount; i++) {
        file << patients[i].id << endl;
        file << patients[i].name << endl;
        file << patients[i].gender << endl;
        file << patients[i].age << endl;
        file << patients[i].height << endl;
        file << patients[i].weight << endl;
        file << patients[i].steps << endl;
        file << patients[i].calories << endl;
    }

    file.close();
}


// ---------- MENU ----------
void showMenu() {
    cout << "\n===== Patient Health Tracking System =====\n";
    cout << "1. Add New Patient\n";
    cout << "2. View Patient Data\n";
    cout << "3. Check Alerts\n";
    cout << "4. Check Activity Status\n";
    cout << "5. Exit\n";
    cout << "Enter choice: ";
}

// ---------- VALIDATION ----------
bool isValidText(const string& text) {
    if (text.length() == 0)
        return false;

    for (int i = 0; i < text.length(); i++) {
        if (!isalpha(text[i]) && text[i] != ' ')
            return false;
    }
    return true;
}


int getValidInt(const string& msg) {
    int value;
    while (true) {
        cout << msg;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter numbers only.\n";
        } else return value;
    }
}

float getValidFloat(const string& msg) {
    float value;
    while (true) {
        cout << msg;
        cin >> value;
        if (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input! Enter numbers only.\n";
        } else return value;
    }
}

// ---------- ADD PATIENT ----------
void addNewPatient() {
    if (patientCount >= MAX_PATIENTS) {
        cout << "Patient limit reached!\n";
        return;
    }

    Patient &p = patients[patientCount];
    cin.ignore();

    do {
        cout << "Enter Name: ";
        getline(cin, p.name);
    } while (!isValidText(p.name));

    do {
        cout << "Enter Gender: ";
        getline(cin, p.gender);
    } while (!isValidText(p.gender));

    p.age = getValidInt("Enter Age: ");
    p.height = getValidFloat("Enter Height (cm): ");
    p.weight = getValidFloat("Enter Weight (kg): ");

    p.id = nextPatientID++;
    p.steps = 0;
    p.calories = 0;

    patientCount++;
    cout << "Patient added successfully! Patient ID: " << p.id << endl;
}

// ---------- VIEW DATA ----------
void viewPatientData() {
    if (patientCount == 0) {
        cout << "No patient records found.\n";
        return;
    }

    for (int i = 0; i < patientCount; i++) {
        cout << "\nPatient ID: " << patients[i].id << endl;
        cout << "Name: " << patients[i].name << endl;
        cout << "Gender: " << patients[i].gender << endl;
        cout << "Age: " << patients[i].age << endl;
        cout << "Height: " << patients[i].height << " cm\n";
        cout << "Weight: " << patients[i].weight << " kg\n";
    }
}

// ---------- ALERTS ----------
void checkAlerts() {
    int id;
    cout << "Enter Patient ID: ";
    cin >> id;

    Patient* p = NULL;   // <-- FIX HERE

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            p = &patients[i];
            break;
        }
    }

    if (p == NULL) {
        cout << "Patient not found!\n";
        return;
    }

    p->heartRate = getValidInt("Enter Heart Rate: ");
    p->temperature = getValidFloat("Enter Temperature: ");
    p->systolicBP = getValidInt("Enter Systolic BP: ");
    p->diastolicBP = getValidInt("Enter Diastolic BP: ");
    p->spo2 = getValidInt("Enter SpO2: ");

    cout << "\n--- ALERT RESULTS ---\n";

    if (p->heartRate < 60)
        cout << "Heart Rate LOW\n";
    else if (p->heartRate > 100)
        cout << "Heart Rate HIGH\n";
    else
        cout << "Heart Rate Normal\n";

    if (p->temperature < 36)
        cout << "Temperature LOW\n";
    else if (p->temperature > 37.5)
        cout << "Temperature HIGH\n";
    else
        cout << "Temperature Normal\n";

    if (p->systolicBP < 90 || p->diastolicBP < 60)
        cout << "Blood Pressure LOW\n";
    else if (p->systolicBP > 140 || p->diastolicBP > 90)
        cout << "Blood Pressure HIGH\n";
    else
        cout << "Blood Pressure Normal\n";

    if (p->spo2 < 95)
        cout << "Oxygen Level LOW\n";
    else
        cout << "Oxygen Level Normal\n";
}

// ---------- ACTIVITY ----------
void checkActivityStatus() {
    int id;
    cout << "Enter Patient ID: ";
    cin >> id;

    Patient* p = NULL;   // <-- FIX: nullptr ? NULL

    for (int i = 0; i < patientCount; i++) {
        if (patients[i].id == id) {
            p = &patients[i];
            break;
        }
    }

    if (p == NULL) {
        cout << "Patient not found!\n";
        return;
    }

    p->steps = getValidInt("Enter Steps: ");
    p->calories = getValidInt("Enter Calories: ");

    if (p->steps >= 10000 && p->calories >= 400)
        cout << "GOLD BADGE\n";
    else if (p->steps >= 5000)
        cout << "SILVER BADGE\n";
    else
        cout << "BRONZE BADGE\n";
}