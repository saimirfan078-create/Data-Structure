
#include <iostream>
#include <string>
using namespace std;

// Maximum number of cars
const int SIZE = 100;

// Car Structure
struct Car {
    int carID;
    string carName;
    string model;
    int rent;
};

// Global Car Array
Car cars[SIZE];
int carCount = 0;

// Add Car
void addCar() {

    if (carCount >= SIZE) {
        cout << "\nCar storage is full!\n";
        return;
    }

    cout << "\nEnter Car ID: ";
    cin >> cars[carCount].carID;

    cin.ignore();

    cout << "Enter Car Name: ";
    getline(cin, cars[carCount].carName);

    cout << "Enter Car Model: ";
    getline(cin, cars[carCount].model);

    cout << "Enter Daily Rent: ";
    cin >> cars[carCount].rent;

    carCount++;

    cout << "\nCar Added Successfully!\n";
}

// Display All Cars
void displayCars() {

    if (carCount == 0) {
        cout << "\nNo Cars Available!\n";
        return;
    }

    cout << "\n========== AVAILABLE CARS ==========\n";

    for (int i = 0; i < carCount; i++) {

        cout << "\nCar ID: " << cars[i].carID;
        cout << "\nCar Name: " << cars[i].carName;
        cout << "\nCar Model: " << cars[i].model;
        cout << "\nDaily Rent: " << cars[i].rent;
        cout << "\n-----------------------------------\n";
    }
}

// Search Car Using Linear Search
void searchCar() {

    int searchID;
    bool found = false;

    if (carCount == 0) {
        cout << "\nNo Cars Available to Search!\n";
        return;
    }

    cout << "\nEnter Car ID to Search: ";
    cin >> searchID;

    for (int i = 0; i < carCount; i++) {

        if (cars[i].carID == searchID) {

            cout << "\n========== CAR FOUND ==========\n";

            cout << "Car ID: " << cars[i].carID << endl;
            cout << "Car Name: " << cars[i].carName << endl;
            cout << "Car Model: " << cars[i].model << endl;
            cout << "Daily Rent: " << cars[i].rent << endl;

            found = true;
            break;
        }
    }

    if (!found) {
        cout << "\nCar Not Found!\n";
    }
}

// Main Menu
int main() {

    int choice;

    do {

        cout << "\n\n====================================";
        cout << "\n     RENTAL CAR MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Add Car";
        cout << "\n2. Display All Cars";
        cout << "\n3. Search Car";
        cout << "\n4. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                addCar();
                break;

            case 2:
                displayCars();
                break;

            case 3:
                searchCar();
                break;

            case 4:
                cout << "\nThank You for Using Our System!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 4);

    return 0;
}

