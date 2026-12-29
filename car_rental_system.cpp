#include <iostream>
#include <string>
#include <iomanip>
#include <utility>
using namespace std;

// Dates are stored as YYYYMMDD integers for simple comparison.\n
const int START_CAPACITY = 2;
const double DRIVER_FEE_PER_DAY = 300.00;
const double LATE_FEE_PER_DAY = 500.00;

// CAR ARRAYS
int* carIDs = new int[START_CAPACITY];
string* carBrands = new string[START_CAPACITY];
string* carModels = new string[START_CAPACITY];
string* carPlateNumbers = new string[START_CAPACITY];
string* carColors = new string[START_CAPACITY];
int* carYears = new int[START_CAPACITY];
string* carTransmissions = new string[START_CAPACITY];
int* carSeats = new int[START_CAPACITY];
string* carCategories = new string[START_CAPACITY];
double* carPrices = new double[START_CAPACITY];
bool* carRented = new bool[START_CAPACITY];

int carCount = 0;
int carCapacity = START_CAPACITY;

// CUSTOMER ARRAYS
int* customerIDs = new int[START_CAPACITY];
string* customerNames = new string[START_CAPACITY];
string* customerContacts = new string[START_CAPACITY];

int customerCount = 0;
int customerCapacity = START_CAPACITY;

// DRIVER ARRAYS
int* driverIDs = new int[START_CAPACITY];
string* driverNames = new string[START_CAPACITY];
string* driverContacts = new string[START_CAPACITY];
bool* driverBusy = new bool[START_CAPACITY];
bool* driverOnLeave = new bool[START_CAPACITY];

int driverCount = 0;
int driverCapacity = START_CAPACITY;

// RENTAL ARRAYS
int* rentalIDs = new int[START_CAPACITY];
int* rentalCarIDs = new int[START_CAPACITY];
int* rentalCustomerIDs = new int[START_CAPACITY];
int* rentalDriverIDs = new int[START_CAPACITY];

int* rentalDays = new int[START_CAPACITY];
int* rentalStartDates = new int[START_CAPACITY];
int* expectedReturnDates = new int[START_CAPACITY];
bool* rentalStarted = new bool[START_CAPACITY];
int* actualDays = new int[START_CAPACITY];
int* lateDays = new int[START_CAPACITY];

double* baseCosts = new double[START_CAPACITY];
double* driverFees = new double[START_CAPACITY];
double* lateFees = new double[START_CAPACITY];
double* totalCosts = new double[START_CAPACITY];
double* amountPaid = new double[START_CAPACITY];
double* unpaidBalance = new double[START_CAPACITY];

int* paymentDay = new int[START_CAPACITY];

bool* withDriver = new bool[START_CAPACITY];
bool* rentalActive = new bool[START_CAPACITY];
bool* paymentRecorded = new bool[START_CAPACITY];

// PAYMENT HISTORY: one entry for every payment received
int* paymentLogRentalIDs = new int[START_CAPACITY];
int* paymentLogDays = new int[START_CAPACITY];
double* paymentLogAmounts = new double[START_CAPACITY];
int paymentLogCount = 0;
int paymentLogCapacity = START_CAPACITY;

int rentalCount = 0;
int rentalCapacity = START_CAPACITY;
int nextRentalID = 1;

// FUNCTION PROTOTYPES

// Date and availability helpers
bool validDate(int date);
int readDate(const string& prompt);
int dateToSerial(int date);
bool hasScheduleConflict(int carID, int startDate, int endDate);
void displayCarsForRentalDates(int startDate, int endDate);
void startScheduledRental();
void viewRentalSchedule();
void updateDriverStatus();

// Resizing
void resizeCars();
void resizeCustomers();
void resizeDrivers();
void resizeRentals();

// Searching
int findCar(int id);
int findCustomer(int id);
int findDriver(int id);
int findRental(int id);
int findActiveRentalByCar(int carID);

// Main menus
void carManagement();
void customerManagement();
void rentalManagement();
void reportsAndIncome();
void driverManagement();

// Car operations
void addCar();
void displayAllCars();
void searchCar();
void updateCar();
void deleteCar();
void displayCarsByStatus(bool status);
void sortCarsByPrice();

// Customer operations
void addCustomer();
void displayAllCustomers();
void searchCustomer();
void updateCustomer();
void deleteCustomer();

// Driver operations
void addDriver();
void displayAllDrivers();
void updateDriver();
void deleteDriver();
void displayAvailableDrivers();

// Rental operations
void rentCar();
void returnCar();
void recordAdditionalPayment();
void addPaymentRecord(int rentalID, int day, double amount);
void displayAllRentals();
void searchRental();
void calculateRentalCost();
void checkOverdueRentals();
void chooseRentalType();
void assignDriver();

// Reports
void displayDailyIncome();
void displayTotalIncome();
void displayDriverFeeIncome();
void displayLateFeeIncome();
void displayTotalTransactions();

// Memory
void freeMemory();


bool validDate(int date)
{
    int year = date / 10000;
    int month = (date / 100) % 100;
    int day = date % 100;
    if (year < 2000 || month < 1 || month > 12) return false;
    int monthDays[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    bool leap = (year % 400 == 0) || (year % 4 == 0 && year % 100 != 0);
    if (leap) monthDays[1] = 29;
    return day >= 1 && day <= monthDays[month - 1];
}

int readDate(const string& prompt)
{
    int date;
    do {
        cout << prompt << " (YYYYMMDD, example 20270105): ";
        cin >> date;
        if (!validDate(date)) cout << "Invalid date. Please try again.\n";
    } while (!validDate(date));
    return date;
}

int dateToSerial(int date)
{
    int y = date / 10000, m = (date / 100) % 100, d = date % 100;
    y -= (m <= 2);
    int era = (y >= 0 ? y : y - 399) / 400;
    unsigned yoe = static_cast<unsigned>(y - era * 400);
    unsigned doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    unsigned doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + static_cast<int>(doe);
}

bool hasScheduleConflict(int carID, int startDate, int endDate)
{
    for (int i = 0; i < rentalCount; i++) {
        if (rentalCarIDs[i] == carID && rentalActive[i]) {
            // Inclusive date ranges: same-day bookings conflict.
            if (startDate <= expectedReturnDates[i] &&
                endDate >= rentalStartDates[i]) return true;
        }
    }
    return false;
}

void displayCarsForRentalDates(int startDate, int endDate)
{
    cout << "\n====== CAR AVAILABILITY FOR SELECTED DATES ======\n";
    bool found = false;
    for (int i = 0; i < carCount; i++) {
        bool conflict = hasScheduleConflict(carIDs[i], startDate, endDate);
        if (!conflict && !carRented[i]) {
            cout << "Car ID: " << carIDs[i] << " | " << carBrands[i]
                 << " " << carModels[i] << " | Plate: " << carPlateNumbers[i]
                 << " | Category: " << carCategories[i]
                 << " | Price/day: P" << fixed << setprecision(2)
                 << carPrices[i] << " | AVAILABLE\n";
            found = true;
        } else {
            cout << "Car ID: " << carIDs[i] << " | " << carBrands[i]
                 << " " << carModels[i] << " | UNAVAILABLE for selected dates\n";
        }
    }
    if (!found) cout << "No cars are available for those dates.\n";
}

void startScheduledRental()
{
    int id;
    cout << "\nEnter Rental ID to start: "; cin >> id;
    int i = findRental(id);
    if (i == -1 || !rentalActive[i]) {
        cout << "Active scheduled rental not found.\n"; return;
    }
    if (rentalStarted[i]) {
        cout << "This rental has already started.\n"; return;
    }
    int today = readDate("Enter today's date");
    if (dateToSerial(today) < dateToSerial(rentalStartDates[i])) {
        cout << "This rental cannot start before its scheduled start date.\n"; return;
    }
    int carIndex = findCar(rentalCarIDs[i]);
    if (carIndex == -1 || carRented[carIndex]) {
        cout << "Car is not currently available to start this rental.\n"; return;
    }
    carRented[carIndex] = true;
    rentalStarted[i] = true;
    cout << "Rental started. Car status is now RENTED.\n";
}

void viewRentalSchedule()
{
    cout << "\n========== RENTAL SCHEDULE =========\n";
    bool found = false;
    for (int i = 0; i < rentalCount; i++) {
        if (rentalActive[i]) {
            cout << "Rental ID: " << rentalIDs[i]
                 << " | Car ID: " << rentalCarIDs[i]
                 << " | Customer ID: " << rentalCustomerIDs[i]
                 << " | Start: " << rentalStartDates[i]
                 << " | Expected return: " << expectedReturnDates[i]
                 << " | Status: " << (rentalStarted[i] ? "Ongoing" : "Scheduled")
                 << "\n";
            found = true;
        }
    }
    if (!found) cout << "No active or scheduled rentals.\n";
}

void updateDriverStatus()
{
    int id, choice;
    cout << "\nEnter Driver ID: ";
    cin >> id;
    int i = findDriver(id);
    if (i == -1) { cout << "Driver not found.\n"; return; }
    if (driverBusy[i]) {
        cout << "This driver is assigned to an active rental. Return the car before changing status.\n";
        return;
    }
    cout << "1. Available\n2. On Leave\nChoose new status: ";
    cin >> choice;
    if (choice == 1) driverOnLeave[i] = false;
    else if (choice == 2) driverOnLeave[i] = true;
    else { cout << "Invalid status choice.\n"; return; }
    cout << "Driver status updated.\n";
}

// MAIN FUNCTION
int main()
{
    int choice;

    do
    {
        cout << "\n========== CAR RENTAL MANAGEMENT SYSTEM ==========\n";
        cout << "1. Car Management\n";
        cout << "2. Customer Management\n";
        cout << "3. Rental Management\n";
        cout << "4. Reports and Income\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                carManagement();
                break;

            case 2:
                customerManagement();
                break;

            case 3:
                rentalManagement();
                break;

            case 4:
                reportsAndIncome();
                break;

            case 5:
                cout << "\nExiting the system...\n";
                break;

            default:
                cout << "\nInvalid choice.\n";
        }

    } while (choice != 5);

    freeMemory();

    cout << "\nAll dynamic memory has been released.\n";
    cout << "Thank you for using the system!\n";

    return 0;
}

// RESIZING FUNCTIONS
void resizeCars()
{
    int newCapacity = carCapacity * 2;
    int* newIDs = new int[newCapacity];
    string* newBrands = new string[newCapacity];
    string* newModels = new string[newCapacity];
    string* newPlates = new string[newCapacity];
    string* newColors = new string[newCapacity];
    int* newYears = new int[newCapacity];
    string* newTransmissions = new string[newCapacity];
    int* newSeats = new int[newCapacity];
    string* newCategories = new string[newCapacity];
    double* newPrices = new double[newCapacity];
    bool* newRented = new bool[newCapacity];

    for (int i = 0; i < carCount; i++) {
        newIDs[i] = carIDs[i]; newBrands[i] = carBrands[i];
        newModels[i] = carModels[i]; newPlates[i] = carPlateNumbers[i];
        newColors[i] = carColors[i]; newYears[i] = carYears[i];
        newTransmissions[i] = carTransmissions[i]; newSeats[i] = carSeats[i];
        newCategories[i] = carCategories[i]; newPrices[i] = carPrices[i];
        newRented[i] = carRented[i];
    }

    delete[] carIDs; delete[] carBrands; delete[] carModels;
    delete[] carPlateNumbers; delete[] carColors; delete[] carYears;
    delete[] carTransmissions; delete[] carSeats; delete[] carCategories;
    delete[] carPrices; delete[] carRented;

    carIDs = newIDs; carBrands = newBrands; carModels = newModels;
    carPlateNumbers = newPlates; carColors = newColors; carYears = newYears;
    carTransmissions = newTransmissions; carSeats = newSeats;
    carCategories = newCategories; carPrices = newPrices; carRented = newRented;
    carCapacity = newCapacity;
    cout << "\nCar capacity increased to " << carCapacity << ".\n";
}

void resizeCustomers()
{
    int newCapacity = customerCapacity * 2;

    int* newIDs = new int[newCapacity];
    string* newNames = new string[newCapacity];
    string* newContacts = new string[newCapacity];

    for (int i = 0; i < customerCount; i++)
    {
        newIDs[i] = customerIDs[i];
        newNames[i] = customerNames[i];
        newContacts[i] = customerContacts[i];
    }

    delete[] customerIDs;
    delete[] customerNames;
    delete[] customerContacts;

    customerIDs = newIDs;
    customerNames = newNames;
    customerContacts = newContacts;

    customerCapacity = newCapacity;

    cout << "\nCustomer capacity increased to "
         << customerCapacity << ".\n";
}

void resizeDrivers()
{
    int newCapacity = driverCapacity * 2;
    int* newIDs = new int[newCapacity];
    string* newNames = new string[newCapacity];
    string* newContacts = new string[newCapacity];
    bool* newBusy = new bool[newCapacity];
    bool* newOnLeave = new bool[newCapacity];

    for (int i = 0; i < driverCount; i++) {
        newIDs[i] = driverIDs[i]; newNames[i] = driverNames[i];
        newContacts[i] = driverContacts[i]; newBusy[i] = driverBusy[i];
        newOnLeave[i] = driverOnLeave[i];
    }

    delete[] driverIDs; delete[] driverNames; delete[] driverContacts;
    delete[] driverBusy; delete[] driverOnLeave;
    driverIDs = newIDs; driverNames = newNames; driverContacts = newContacts;
    driverBusy = newBusy; driverOnLeave = newOnLeave;
    driverCapacity = newCapacity;
    cout << "\nDriver capacity increased to " << driverCapacity << ".\n";
}

void resizeRentals()
{
    int n = rentalCapacity * 2;
    int* a = new int[n]; int* b = new int[n]; int* c = new int[n];
    int* d = new int[n]; int* days = new int[n]; int* starts = new int[n];
    int* ends = new int[n]; bool* started = new bool[n];
    int* actual = new int[n]; int* late = new int[n];
    double* base = new double[n]; double* driver = new double[n];
    double* lateFee = new double[n]; double* total = new double[n];
    double* paid = new double[n]; double* balance = new double[n];
    int* payDay = new int[n]; bool* hasDriver = new bool[n];
    bool* active = new bool[n]; bool* recorded = new bool[n];

    for (int i = 0; i < rentalCount; i++) {
        a[i]=rentalIDs[i]; b[i]=rentalCarIDs[i]; c[i]=rentalCustomerIDs[i];
        d[i]=rentalDriverIDs[i]; days[i]=rentalDays[i];
        starts[i]=rentalStartDates[i]; ends[i]=expectedReturnDates[i];
        started[i]=rentalStarted[i]; actual[i]=actualDays[i]; late[i]=lateDays[i];
        base[i]=baseCosts[i]; driver[i]=driverFees[i]; lateFee[i]=lateFees[i];
        total[i]=totalCosts[i]; paid[i]=amountPaid[i]; balance[i]=unpaidBalance[i];
        payDay[i]=paymentDay[i]; hasDriver[i]=withDriver[i];
        active[i]=rentalActive[i]; recorded[i]=paymentRecorded[i];
    }

    delete[] rentalIDs; delete[] rentalCarIDs; delete[] rentalCustomerIDs;
    delete[] rentalDriverIDs; delete[] rentalDays; delete[] rentalStartDates;
    delete[] expectedReturnDates; delete[] rentalStarted;
    delete[] actualDays; delete[] lateDays; delete[] baseCosts;
    delete[] driverFees; delete[] lateFees; delete[] totalCosts;
    delete[] amountPaid; delete[] unpaidBalance; delete[] paymentDay;
    delete[] withDriver; delete[] rentalActive; delete[] paymentRecorded;

    rentalIDs=a; rentalCarIDs=b; rentalCustomerIDs=c; rentalDriverIDs=d;
    rentalDays=days; rentalStartDates=starts; expectedReturnDates=ends;
    rentalStarted=started; actualDays=actual; lateDays=late;
    baseCosts=base; driverFees=driver; lateFees=lateFee; totalCosts=total;
    amountPaid=paid; unpaidBalance=balance; paymentDay=payDay;
    withDriver=hasDriver; rentalActive=active; paymentRecorded=recorded;
    rentalCapacity=n;
    cout << "\nRental capacity increased to " << rentalCapacity << ".\n";
}

// SEARCHING FUNCTIONS

int findCar(int id)
{
    for (int i = 0; i < carCount; i++)
    {
        if (carIDs[i] == id)
            return i;
    }

    return -1;
}

int findCustomer(int id)
{
    for (int i = 0; i < customerCount; i++)
    {
        if (customerIDs[i] == id)
            return i;
    }

    return -1;
}

int findDriver(int id)
{
    for (int i = 0; i < driverCount; i++)
    {
        if (driverIDs[i] == id)
            return i;
    }

    return -1;
}

int findRental(int id)
{
    for (int i = 0; i < rentalCount; i++)
    {
        if (rentalIDs[i] == id)
            return i;
    }

    return -1;
}

int findActiveRentalByCar(int carID)
{
    for (int i = 0; i < rentalCount; i++)
        if (rentalCarIDs[i] == carID && rentalActive[i] && rentalStarted[i])
            return i;
    return -1;
}

// MAIN MENU 1: CAR MANAGEMENT
void carManagement()
{
    int choice;

    do
    {
        cout << "\n========== CAR MANAGEMENT ==========\n";
        cout << "1. Add New Car\n";
        cout << "2. Display All Cars\n";
        cout << "3. Search Car\n";
        cout << "4. Update Car Information\n";
        cout << "5. Delete Car\n";
        cout << "6. Display Available Cars\n";
        cout << "7. Display Rented Cars\n";
        cout << "8. Sort Cars by Rental Price\n";
        cout << "9. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addCar(); break;
            case 2: displayAllCars(); break;
            case 3: searchCar(); break;
            case 4: updateCar(); break;
            case 5: deleteCar(); break;
            case 6: displayCarsByStatus(false); break;
            case 7: displayCarsByStatus(true); break;
            case 8: sortCarsByPrice(); break;
            case 9: break;
            default: cout << "\nInvalid choice.\n";
        }

    } while (choice != 9);
}

void addCar()
{
    int id, year, seats;
    cout << "\nEnter Car ID: "; cin >> id;
    if (findCar(id) != -1) { cout << "Car ID already exists.\n"; return; }
    if (carCount == carCapacity) resizeCars();

    cout << "Enter Plate Number: ";
    cin >> ws; getline(cin, carPlateNumbers[carCount]);
    for (int i = 0; i < carCount; i++) {
        if (carPlateNumbers[i] == carPlateNumbers[carCount]) {
            cout << "Plate number already exists.\n"; return;
        }
    }
    cout << "Enter Brand: "; getline(cin, carBrands[carCount]);
    cout << "Enter Model: "; getline(cin, carModels[carCount]);
    cout << "Enter Year Model: "; cin >> year;
    if (year < 1886 || year > 2100) { cout << "Invalid year model.\n"; return; }
    carYears[carCount] = year;
    cout << "Enter Color: "; cin >> ws; getline(cin, carColors[carCount]);
    cout << "Enter Transmission (Manual/Automatic): ";
    getline(cin, carTransmissions[carCount]);
    cout << "Enter Seating Capacity: "; cin >> seats;
    if (seats <= 0) { cout << "Seating capacity must be positive.\n"; return; }
    carSeats[carCount] = seats;
    cout << "Enter Car Category (Small/Sedan/MPV/SUV/Van): ";
    cin >> ws; getline(cin, carCategories[carCount]);
    cout << "Enter Rental Price per Day: "; cin >> carPrices[carCount];
    if (carPrices[carCount] < 0) { cout << "Price cannot be negative.\n"; return; }

    carIDs[carCount] = id;
    carRented[carCount] = false;
    carCount++;
    cout << "\nCar added successfully! Initial status: AVAILABLE.\n";
}

void displayAllCars()
{
    if (carCount == 0) { cout << "\nNo car records found.\n"; return; }
    cout << "\n========== ALL CARS =========\n";
    for (int i = 0; i < carCount; i++) {
        bool reserved = false;
        for (int j = 0; j < rentalCount; j++)
            if (rentalCarIDs[j] == carIDs[i] && rentalActive[j] && !rentalStarted[j])
                reserved = true;
        cout << "\nCar ID: " << carIDs[i] << "\nPlate: " << carPlateNumbers[i]
             << "\nBrand: " << carBrands[i] << "\nModel: " << carModels[i]
             << "\nYear: " << carYears[i] << "\nColor: " << carColors[i]
             << "\nTransmission: " << carTransmissions[i]
             << "\nSeats: " << carSeats[i] << "\nCategory: " << carCategories[i]
             << "\nPrice per Day: P" << fixed << setprecision(2) << carPrices[i]
             << "\nStatus: " << (carRented[i] ? "RENTED" : (reserved ? "RESERVED" : "AVAILABLE"))
             << "\n-----------------------------\n";
    }
}

void searchCar()
{
    int id; cout << "\nEnter Car ID: "; cin >> id;
    int i = findCar(id);
    if (i == -1) { cout << "\nCar not found.\n"; return; }
    cout << "\nCar ID: " << carIDs[i] << "\nPlate: " << carPlateNumbers[i]
         << "\nBrand: " << carBrands[i] << "\nModel: " << carModels[i]
         << "\nYear: " << carYears[i] << "\nColor: " << carColors[i]
         << "\nTransmission: " << carTransmissions[i]
         << "\nSeats: " << carSeats[i] << "\nCategory: " << carCategories[i]
         << "\nPrice per Day: P" << carPrices[i]
         << "\nStatus: " << (carRented[i] ? "RENTED" : "AVAILABLE") << endl;
}

void updateCar()
{
    int id; cout << "\nEnter Car ID to update: "; cin >> id;
    int i = findCar(id);
    if (i == -1) { cout << "Car not found.\n"; return; }
    if (carRented[i]) { cout << "Cannot update a car while it is rented.\n"; return; }
    cout << "New Plate Number: "; cin >> ws; getline(cin, carPlateNumbers[i]);
    cout << "New Brand: "; getline(cin, carBrands[i]);
    cout << "New Model: "; getline(cin, carModels[i]);
    cout << "New Year Model: "; cin >> carYears[i];
    cout << "New Color: "; cin >> ws; getline(cin, carColors[i]);
    cout << "New Transmission: "; getline(cin, carTransmissions[i]);
    cout << "New Seating Capacity: "; cin >> carSeats[i];
    cout << "New Category: "; cin >> ws; getline(cin, carCategories[i]);
    cout << "New Rental Price per Day: "; cin >> carPrices[i];
    if (carYears[i] < 1886 || carYears[i] > 2100 || carSeats[i] <= 0 || carPrices[i] < 0) {
        cout << "Invalid information entered. Please update the record again.\n"; return;
    }
    cout << "Car information updated.\n";
}

void deleteCar()
{
    int id; cout << "\nEnter Car ID to delete: "; cin >> id;
    int index = findCar(id);
    if (index == -1) { cout << "Car not found.\n"; return; }
    if (carRented[index]) { cout << "Cannot delete a rented car.\n"; return; }
    for (int j = 0; j < rentalCount; j++)
        if (rentalCarIDs[j] == id && rentalActive[j]) {
            cout << "Cannot delete a car with an active/future booking.\n"; return;
        }
    for (int j = 0; j < rentalCount; j++)
        if (rentalCarIDs[j] == id) {
            cout << "Cannot delete a car with rental history.\n"; return;
        }
    for (int i = index; i < carCount - 1; i++) {
        carIDs[i]=carIDs[i+1]; carBrands[i]=carBrands[i+1]; carModels[i]=carModels[i+1];
        carPlateNumbers[i]=carPlateNumbers[i+1]; carColors[i]=carColors[i+1];
        carYears[i]=carYears[i+1]; carTransmissions[i]=carTransmissions[i+1];
        carSeats[i]=carSeats[i+1]; carCategories[i]=carCategories[i+1];
        carPrices[i]=carPrices[i+1]; carRented[i]=carRented[i+1];
    }
    carCount--;
    cout << "Car deleted successfully.\n";
}

void displayCarsByStatus(bool status)
{
    bool found = false;
    cout << (status ? "\n========== RENTED CARS ==========\n" : "\n========== AVAILABLE CARS ==========\n");
    for (int i = 0; i < carCount; i++) {
        bool isUnavailable = carRented[i];
        if (!status) {
            bool hasBooking = false;
            for (int j = 0; j < rentalCount; j++)
                if (rentalCarIDs[j] == carIDs[i] && rentalActive[j]) hasBooking = true;
            if (!isUnavailable && !hasBooking) {
                cout << "Car ID: " << carIDs[i] << " | " << carBrands[i] << " " << carModels[i]
                     << " | Plate: " << carPlateNumbers[i] << " | AVAILABLE\n";
                found = true;
            }
        } else if (isUnavailable) {
            cout << "Car ID: " << carIDs[i] << " | " << carBrands[i] << " " << carModels[i]
                 << " | Plate: " << carPlateNumbers[i] << " | RENTED\n";
            found = true;
        }
    }
    if (!found) cout << "No matching cars found.\n";
}

void sortCarsByPrice()
{
    for (int i = 0; i < carCount - 1; i++)
        for (int j = 0; j < carCount - i - 1; j++)
            if (carPrices[j] > carPrices[j+1]) {
                swap(carIDs[j],carIDs[j+1]); swap(carBrands[j],carBrands[j+1]);
                swap(carModels[j],carModels[j+1]); swap(carPlateNumbers[j],carPlateNumbers[j+1]);
                swap(carColors[j],carColors[j+1]); swap(carYears[j],carYears[j+1]);
                swap(carTransmissions[j],carTransmissions[j+1]); swap(carSeats[j],carSeats[j+1]);
                swap(carCategories[j],carCategories[j+1]); swap(carPrices[j],carPrices[j+1]);
                swap(carRented[j],carRented[j+1]);
            }
    cout << "\nCars sorted by rental price.\n";
    displayAllCars();
}

// MAIN MENU 2: CUSTOMER MANAGEMENT

void customerManagement()
{
    int choice;

    do
    {
        cout << "\n========== CUSTOMER MANAGEMENT ==========\n";
        cout << "1. Add New Customer\n";
        cout << "2. Display All Customers\n";
        cout << "3. Search Customer\n";
        cout << "4. Update Customer Information\n";
        cout << "5. Delete Customer\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: addCustomer(); break;
            case 2: displayAllCustomers(); break;
            case 3: searchCustomer(); break;
            case 4: updateCustomer(); break;
            case 5: deleteCustomer(); break;
            case 6: break;
            default: cout << "\nInvalid choice.\n";
        }

    } while (choice != 6);
}

void addCustomer()
{
    int id;

    cout << "\nEnter Customer ID: ";
    cin >> id;

    if (findCustomer(id) != -1)
    {
        cout << "Customer ID already exists.\n";
        return;
    }

    if (customerCount == customerCapacity)
        resizeCustomers();

    customerIDs[customerCount] = id;

    cout << "Enter Customer Name: ";
    cin >> ws;
    getline(cin, customerNames[customerCount]);

    cout << "Enter Contact Number: ";
    getline(cin, customerContacts[customerCount]);

    customerCount++;

    cout << "\nCustomer added successfully.\n";
}

void displayAllCustomers()
{
    if (customerCount == 0)
    {
        cout << "\nNo customer records found.\n";
        return;
    }

    cout << "\n========== ALL CUSTOMERS ==========\n";

    for (int i = 0; i < customerCount; i++)
    {
        cout << "\nCustomer ID: " << customerIDs[i];
        cout << "\nName: " << customerNames[i];
        cout << "\nContact: " << customerContacts[i];
        cout << "\n-----------------------------\n";
    }
}

void searchCustomer()
{
    int id;

    cout << "\nEnter Customer ID: ";
    cin >> id;

    int index = findCustomer(id);

    if (index == -1)
    {
        cout << "\nCustomer not found.\n";
        return;
    }

    cout << "\nCustomer ID: " << customerIDs[index];
    cout << "\nName: " << customerNames[index];
    cout << "\nContact: " << customerContacts[index] << endl;
}

void updateCustomer()
{
    int id;

    cout << "\nEnter Customer ID to update: ";
    cin >> id;

    int index = findCustomer(id);

    if (index == -1)
    {
        cout << "\nCustomer not found.\n";
        return;
    }

    cout << "Enter New Name: ";
    cin >> ws;
    getline(cin, customerNames[index]);

    cout << "Enter New Contact Number: ";
    getline(cin, customerContacts[index]);

    cout << "\nCustomer information updated.\n";
}

void deleteCustomer()
{
    int id;

    cout << "\nEnter Customer ID to delete: ";
    cin >> id;

    int index = findCustomer(id);

    if (index == -1)
    {
        cout << "\nCustomer not found.\n";
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentalCustomerIDs[i] == id)
        {
            cout << "\nCannot delete a customer with rental history.\n";
            return;
        }
    }

    for (int i = index; i < customerCount - 1; i++)
    {
        customerIDs[i] = customerIDs[i + 1];
        customerNames[i] = customerNames[i + 1];
        customerContacts[i] = customerContacts[i + 1];
    }

    customerCount--;

    cout << "\nCustomer deleted successfully.\n";
}

// DRIVER MANAGEMENT
void driverManagement()
{
    int choice;
    do {
        cout << "\n========== DRIVER MANAGEMENT ==========\n";
        cout << "1. Add New Driver\n";
        cout << "2. Display All Drivers\n";
        cout << "3. Update Driver Information\n";
        cout << "4. Delete Driver\n";
        cout << "5. Display Available Drivers\n";
        cout << "6. Update Driver Status (Available / On Leave)\n";
        cout << "7. Back to Rental Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: addDriver(); break;
            case 2: displayAllDrivers(); break;
            case 3: updateDriver(); break;
            case 4: deleteDriver(); break;
            case 5: displayAvailableDrivers(); break;
            case 6: updateDriverStatus(); break;
            case 7: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 7);
}

void addDriver()
{
    int id; cout << "\nEnter Driver ID: "; cin >> id;
    if (findDriver(id) != -1) { cout << "Driver ID already exists.\n"; return; }
    if (driverCount == driverCapacity) resizeDrivers();
    driverIDs[driverCount] = id;
    cout << "Enter Driver Name: "; cin >> ws; getline(cin, driverNames[driverCount]);
    cout << "Enter Driver Contact Number: "; getline(cin, driverContacts[driverCount]);
    driverBusy[driverCount] = false;
    driverOnLeave[driverCount] = false;
    driverCount++;
    cout << "Driver added successfully. Status: AVAILABLE.\n";
}

void displayAllDrivers()
{
    if (driverCount == 0) { cout << "No driver records found.\n"; return; }
    cout << "\n========== ALL DRIVERS =========\n";
    for (int i = 0; i < driverCount; i++) {
        cout << "\nDriver ID: " << driverIDs[i] << "\nName: " << driverNames[i]
             << "\nContact: " << driverContacts[i] << "\nStatus: "
             << (driverOnLeave[i] ? "ON LEAVE" : (driverBusy[i] ? "ASSIGNED" : "AVAILABLE"))
             << "\n-----------------------------\n";
    }
}

void updateDriver()
{
    int id;

    cout << "\nEnter Driver ID to update: ";
    cin >> id;

    int index = findDriver(id);

    if (index == -1)
    {
        cout << "\nDriver not found.\n";
        return;
    }

    cout << "Enter New Driver Name: ";
    cin >> ws;
    getline(cin, driverNames[index]);

    cout << "Enter New Contact Number: ";
    getline(cin, driverContacts[index]);

    cout << "\nDriver information updated.\n";
}

void deleteDriver()
{
    int id;

    cout << "\nEnter Driver ID to delete: ";
    cin >> id;

    int index = findDriver(id);

    if (index == -1)
    {
        cout << "\nDriver not found.\n";
        return;
    }

    if (driverBusy[index])
    {
        cout << "\nCannot delete a driver who is currently assigned.\n";
        return;
    }

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentalDriverIDs[i] == id)
        {
            cout << "\nCannot delete a driver with rental history.\n";
            return;
        }
    }

    for (int i = index; i < driverCount - 1; i++)
    {
        driverIDs[i] = driverIDs[i + 1];
        driverNames[i] = driverNames[i + 1];
        driverContacts[i] = driverContacts[i + 1];
        driverBusy[i] = driverBusy[i + 1];
        driverOnLeave[i] = driverOnLeave[i + 1];
    }

    driverCount--;

    cout << "\nDriver deleted successfully.\n";
}

void displayAvailableDrivers()
{
    bool found = false;
    cout << "\n========== AVAILABLE DRIVERS =========\n";
    for (int i = 0; i < driverCount; i++)
        if (!driverBusy[i] && !driverOnLeave[i]) {
            cout << "Driver ID: " << driverIDs[i] << " | " << driverNames[i]
                 << " | " << driverContacts[i] << "\n";
            found = true;
        }
    if (!found) cout << "No available drivers.\n";
}

// ==========================================
// MAIN MENU 3: RENTAL MANAGEMENT
// ==========================================

void rentalManagement()
{
    int choice;
    do {
        cout << "\n========== RENTAL MANAGEMENT ==========\n";
        cout << "1. Schedule a Rental / Rent a Car\n";
        cout << "2. Start Scheduled Rental\n";
        cout << "3. Return a Car\n";
        cout << "4. Display All Rentals\n";
        cout << "5. View Rental Schedule\n";
        cout << "6. Search Rental\n";
        cout << "7. Calculate Rental Cost\n";
        cout << "8. Check Overdue Rentals\n";
        cout << "9. Choose Rental Type\n";
        cout << "10. Assign Driver to Rental\n";
        cout << "11. Display Available Drivers\n";
        cout << "12. Manage Drivers\n";
        cout << "13. Record Additional Payment\n";
        cout << "14. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;
        switch (choice) {
            case 1: rentCar(); break;
            case 2: startScheduledRental(); break;
            case 3: returnCar(); break;
            case 4: displayAllRentals(); break;
            case 5: viewRentalSchedule(); break;
            case 6: searchRental(); break;
            case 7: calculateRentalCost(); break;
            case 8: checkOverdueRentals(); break;
            case 9: chooseRentalType(); break;
            case 10: assignDriver(); break;
            case 11: displayAvailableDrivers(); break;
            case 12: driverManagement(); break;
            case 13: recordAdditionalPayment(); break;
			case 14: break;
            default: cout << "Invalid choice.\n";
        }
    } while (choice != 14);
}

// RENT A CAR

void rentCar()
{
    int carID, customerID, type;
    if (carCount == 0 || customerCount == 0) {
        cout << "Add at least one car and one customer first.\n"; return;
    }
    int startDate = readDate("Enter rental start date");
    int endDate = readDate("Enter expected return date");
    if (dateToSerial(endDate) <= dateToSerial(startDate)) {
        cout << "Expected return date must be after the start date.\n"; return;
    }

    displayCarsForRentalDates(startDate, endDate);
    cout << "\nEnter Car ID to schedule: "; cin >> carID;
    int carIndex = findCar(carID);
    if (carIndex == -1) { cout << "Car not found.\n"; return; }
    if (carRented[carIndex] || hasScheduleConflict(carID, startDate, endDate)) {
        cout << "This car is unavailable for the selected dates.\n"; return;
    }

    cout << "Enter Customer ID: "; cin >> customerID;
    if (findCustomer(customerID) == -1) { cout << "Customer not found.\n"; return; }

    cout << "\nChoose Rental Type:\n1. Self-Drive\n2. With Driver\nChoice: ";
    cin >> type;
    if (type != 1 && type != 2) { cout << "Invalid rental type.\n"; return; }

    int driverIndex = -1;
    if (type == 2) {
        displayAvailableDrivers();
        int driverID;
        cout << "Enter Driver ID to reserve: "; cin >> driverID;
        driverIndex = findDriver(driverID);
        if (driverIndex == -1 || driverBusy[driverIndex] || driverOnLeave[driverIndex]) {
            cout << "Driver not found or not available.\n"; return;
        }
    }

    if (rentalCount == rentalCapacity) resizeRentals();
    int i = rentalCount;
    rentalIDs[i] = nextRentalID;
    rentalCarIDs[i] = carID;
    rentalCustomerIDs[i] = customerID;
    rentalStartDates[i] = startDate;
    expectedReturnDates[i] = endDate;
    rentalDays[i] = dateToSerial(endDate) - dateToSerial(startDate);
    rentalStarted[i] = false;
    actualDays[i] = 0;
    lateDays[i] = 0;
    baseCosts[i] = carPrices[carIndex] * rentalDays[i];
    withDriver[i] = (type == 2);
    if (withDriver[i]) {
        rentalDriverIDs[i] = driverIDs[driverIndex];
        driverFees[i] = DRIVER_FEE_PER_DAY * rentalDays[i];
        driverBusy[driverIndex] = true; // reserved for this scheduled booking
    } else {
        rentalDriverIDs[i] = -1;
        driverFees[i] = 0;
    }
    lateFees[i] = 0;
    totalCosts[i] = baseCosts[i] + driverFees[i];
    amountPaid[i] = 0;
    unpaidBalance[i] = totalCosts[i];
    paymentDay[i] = 0;
    paymentRecorded[i] = false;
    rentalActive[i] = true;
    // A future booking is RESERVED, not yet physically RENTED.
    carRented[carIndex] = false;

    cout << "\n========== RENTAL SCHEDULED =========\n";
    cout << "Rental ID: " << nextRentalID << "\nCar: "
         << carBrands[carIndex] << " " << carModels[carIndex]
         << "\nCustomer ID: " << customerID
         << "\nStart Date: " << startDate
         << "\nExpected Return Date: " << endDate
         << "\nRental Days: " << rentalDays[i]
         << "\nRental Type: " << (withDriver[i] ? "With Driver" : "Self-Drive")
         << "\nBase Cost: P" << baseCosts[i]
         << "\nDriver Fee: P" << driverFees[i]
         << "\nEstimated Total: P" << totalCosts[i]
         << "\nStatus: SCHEDULED\n";
    rentalCount++;
    nextRentalID++;
}

// RETURN A CAR AND RECORD PAYMENT
void returnCar()
{
    int carID, dayNumber;
    cout << "\nEnter Car ID to return: "; cin >> carID;
    int carIndex = findCar(carID);
    if (carIndex == -1) { cout << "Car not found.\n"; return; }
    int i = findActiveRentalByCar(carID);
    if (i == -1) {
        cout << "No ongoing rental found for this car. Start the scheduled rental first.\n";
        return;
    }

    int actualReturnDate = readDate("Enter actual return date");
    if (dateToSerial(actualReturnDate) <= dateToSerial(rentalStartDates[i])) {
        cout << "Return date must be after the rental start date.\n"; return;
    }
    actualDays[i] = dateToSerial(actualReturnDate) - dateToSerial(rentalStartDates[i]);
    lateDays[i] = (dateToSerial(actualReturnDate) > dateToSerial(expectedReturnDates[i]))
        ? dateToSerial(actualReturnDate) - dateToSerial(expectedReturnDates[i]) : 0;

    lateFees[i] = lateDays[i] * LATE_FEE_PER_DAY;
    baseCosts[i] = carPrices[carIndex] * actualDays[i];
    if (withDriver[i]) driverFees[i] = DRIVER_FEE_PER_DAY * actualDays[i];
    totalCosts[i] = baseCosts[i] + driverFees[i] + lateFees[i];

    cout << "\n========== RETURN DETAILS ==========\n"
         << "Actual Return Date: " << actualReturnDate
         << "\nActual Rental Days: " << actualDays[i]
         << "\nBase Rental Cost: P" << baseCosts[i]
         << "\nDriver Fee: P" << driverFees[i]
         << "\nLate Days: " << lateDays[i]
         << "\nLate Fee: P" << lateFees[i]
         << "\nTotal Amount Due: P" << totalCosts[i] << endl;

    cout << "Enter Payment Amount: P"; cin >> amountPaid[i];
    if (amountPaid[i] < 0 || amountPaid[i] > totalCosts[i]) {
        cout << "Invalid payment. Payment set to zero.\n";
        amountPaid[i] = 0;
    }
    unpaidBalance[i] = totalCosts[i] - amountPaid[i];
    cout << "Enter payment day number (1-31): "; cin >> dayNumber;
    if (dayNumber < 1 || dayNumber > 31) {
        cout << "Invalid day. Payment day set to 1.\n"; dayNumber = 1;
    }
    paymentDay[i] = dayNumber;
    paymentRecorded[i] = (amountPaid[i] > 0);
    if (amountPaid[i] > 0)
        addPaymentRecord(rentalIDs[i], dayNumber, amountPaid[i]);
    rentalActive[i] = false;
    rentalStarted[i] = false;
    carRented[carIndex] = false;

    if (withDriver[i]) {
        int driverIndex = findDriver(rentalDriverIDs[i]);
        if (driverIndex != -1) driverBusy[driverIndex] = false;
    }
    cout << "\n========== CAR RETURNED ==========\n"
         << "Amount Paid: P" << amountPaid[i]
         << "\nUnpaid Balance: P" << unpaidBalance[i]
         << "\nPayment Status: " << (unpaidBalance[i] <= 0.005 ? "FULLY PAID" : (amountPaid[i] > 0 ? "PARTIALLY PAID" : "UNPAID"))
         << "\nPayment Status: "
         << (unpaidBalance[i] <= 0.005 ? "FULLY PAID" : (amountPaid[i] > 0 ? "PARTIALLY PAID" : "UNPAID")) << endl;
}

// RECORD A PAYMENT RECEIVED (keeps a separate history entry)
void addPaymentRecord(int rentalID, int day, double amount)
{
    if (amount <= 0) return;

    if (paymentLogCount == paymentLogCapacity)
    {
        int newCapacity = paymentLogCapacity * 2;
        int* newRentalIDs = new int[newCapacity];
        int* newDays = new int[newCapacity];
        double* newAmounts = new double[newCapacity];

        for (int i = 0; i < paymentLogCount; i++)
        {
            newRentalIDs[i] = paymentLogRentalIDs[i];
            newDays[i] = paymentLogDays[i];
            newAmounts[i] = paymentLogAmounts[i];
        }

        delete[] paymentLogRentalIDs;
        delete[] paymentLogDays;
        delete[] paymentLogAmounts;

        paymentLogRentalIDs = newRentalIDs;
        paymentLogDays = newDays;
        paymentLogAmounts = newAmounts;
        paymentLogCapacity = newCapacity;
    }

    paymentLogRentalIDs[paymentLogCount] = rentalID;
    paymentLogDays[paymentLogCount] = day;
    paymentLogAmounts[paymentLogCount] = amount;
    paymentLogCount++;
}

// ACCEPT A LATER PAYMENT FOR A RETURNED RENTAL
void recordAdditionalPayment()
{
    int id, day;
    cout << "\nEnter Rental ID: ";
    cin >> id;

    int i = findRental(id);
    if (i == -1)
    {
        cout << "Rental ID not found.\n";
        return;
    }

    if (rentalActive[i])
    {
        cout << "This rental has not been returned yet.\n";
        cout << "Complete the car return before recording a later payment.\n";
        return;
    }

    if (unpaidBalance[i] <= 0.005)
    {
        cout << "This rental is already fully paid. No balance is due.\n";
        return;
    }

    cout << fixed << setprecision(2);
    cout << "\nTotal Cost: P" << totalCosts[i]
         << "\nPreviously Paid: P" << amountPaid[i]
         << "\nRemaining Balance: P" << unpaidBalance[i] << endl;

    double payment;
    cout << "Enter Additional Payment: P";
    cin >> payment;

    if (payment <= 0 || payment > unpaidBalance[i] + 0.005)
    {
        cout << "Invalid payment. Enter an amount greater than zero and not more than the remaining balance.\n";
        return;
    }

    cout << "Enter payment day number (1-31): ";
    cin >> day;
    if (day < 1 || day > 31)
    {
        cout << "Invalid day number. Payment was not recorded.\n";
        return;
    }

    amountPaid[i] += payment;
    unpaidBalance[i] = totalCosts[i] - amountPaid[i];
    if (unpaidBalance[i] < 0.005) unpaidBalance[i] = 0;
    paymentDay[i] = day;
    paymentRecorded[i] = true;
    addPaymentRecord(rentalIDs[i], day, payment);

    cout << "\n========== ADDITIONAL PAYMENT RECORDED =========="
         << "\nRental ID: " << rentalIDs[i]
         << "\nPayment Received: P" << payment
         << "\nTotal Paid: P" << amountPaid[i]
         << "\nRemaining Balance: P" << unpaidBalance[i]
         << "\nPayment Status: "
         << (unpaidBalance[i] <= 0 ? "FULLY PAID" : "PARTIALLY PAID")
         << "\nRental Status: RETURNED\n";
}

// DISPLAY ALL RENTALS
void displayAllRentals()
{
    if (rentalCount == 0) { cout << "No rental records found.\n"; return; }
    cout << "\n========== ALL RENTAL RECORDS =========\n";
    for (int i = 0; i < rentalCount; i++) {
        cout << "\nRental ID: " << rentalIDs[i]
             << "\nCar ID: " << rentalCarIDs[i]
             << "\nCustomer ID: " << rentalCustomerIDs[i]
             << "\nStart Date: " << rentalStartDates[i]
             << "\nExpected Return: " << expectedReturnDates[i]
             << "\nRental Type: " << (withDriver[i] ? "With Driver" : "Self-Drive")
             << "\nDriver ID: " << (withDriver[i] ? rentalDriverIDs[i] : -1)
             << "\nPlanned Days: " << rentalDays[i]
             << "\nStatus: " << (!rentalActive[i] ? "RETURNED" :
                    (rentalStarted[i] ? "ONGOING" : "SCHEDULED"))
             << "\nTotal Cost: P" << totalCosts[i]
             << "\nAmount Paid: P" << amountPaid[i]
             << "\nUnpaid Balance: P" << unpaidBalance[i]
             << "\nPayment Status: " << (unpaidBalance[i] <= 0.005 ? "FULLY PAID" : (amountPaid[i] > 0 ? "PARTIALLY PAID" : "UNPAID"))
             << "\n-----------------------------\n";
    }
}

// SEARCH RENTAL
void searchRental()
{
    int id; cout << "\nEnter Rental ID: "; cin >> id;
    int i = findRental(id);
    if (i == -1) { cout << "Rental not found.\n"; return; }
    cout << "\nRental ID: " << rentalIDs[i]
         << "\nCar ID: " << rentalCarIDs[i]
         << "\nCustomer ID: " << rentalCustomerIDs[i]
         << "\nStart Date: " << rentalStartDates[i]
         << "\nExpected Return Date: " << expectedReturnDates[i]
         << "\nRental Days: " << rentalDays[i]
         << "\nRental Type: " << (withDriver[i] ? "With Driver" : "Self-Drive")
         << "\nDriver ID: " << rentalDriverIDs[i]
         << "\nTotal Cost: P" << totalCosts[i]
         << "\nAmount Paid: P" << amountPaid[i]
         << "\nUnpaid Balance: P" << unpaidBalance[i]
         << "\nPayment Status: " << (unpaidBalance[i] <= 0.005 ? "FULLY PAID" : (amountPaid[i] > 0 ? "PARTIALLY PAID" : "UNPAID"))
         << "\nStatus: " << (!rentalActive[i] ? "RETURNED" :
                 (rentalStarted[i] ? "ONGOING" : "SCHEDULED")) << endl;
}

// CALCULATE RENTAL COST
void calculateRentalCost()
{
    int id;

    cout << "\nEnter Rental ID: ";
    cin >> id;

    int index = findRental(id);

    if (index == -1)
    {
        cout << "\nRental not found.\n";
        return;
    }

    cout << "\n========== RENTAL COST DETAILS ==========\n";
    cout << "Base Rental Cost: P" << baseCosts[index] << endl;
    cout << "Driver Fee: P" << driverFees[index] << endl;
    cout << "Late Fee: P" << lateFees[index] << endl;
    cout << "Total Cost: P" << totalCosts[index] << endl;
    cout << "Amount Paid: P" << amountPaid[index] << endl;
    cout << "Unpaid Balance: P" << unpaidBalance[index] << endl;

    cout << "Payment Status: "
         << (unpaidBalance[index] <= 0.005 ? "FULLY PAID" : (amountPaid[index] > 0 ? "PARTIALLY PAID" : "UNPAID"))
         << endl;
}

// ------------------------------------------
// CHECK OVERDUE RENTALS
// ------------------------------------------

void checkOverdueRentals()
{
    int today = readDate("Enter today's date");
    bool found = false;
    cout << "\n========== OVERDUE RENTALS =========\n";
    for (int i = 0; i < rentalCount; i++) {
        if (rentalActive[i] && rentalStarted[i] &&
            dateToSerial(today) > dateToSerial(expectedReturnDates[i])) {
            int overdue = dateToSerial(today) - dateToSerial(expectedReturnDates[i]);
            cout << "Rental ID: " << rentalIDs[i]
                 << " | Car ID: " << rentalCarIDs[i]
                 << " | Expected return: " << expectedReturnDates[i]
                 << " | Overdue days: " << overdue << "\n";
            found = true;
        }
    }
    if (!found) cout << "No overdue rentals found.\n";
}

// CHOOSE RENTAL TYPE
void chooseRentalType()
{
    int id, choice;

    cout << "\nEnter Rental ID: ";
    cin >> id;

    int index = findRental(id);

    if (index == -1)
    {
        cout << "\nRental not found.\n";
        return;
    }

    if (!rentalActive[index])
    {
        cout << "\nCannot change a completed rental.\n";
        return;
    }

    cout << "\n1. Self-Drive\n";
    cout << "2. With Driver\n";
    cout << "Choose Rental Type: ";
    cin >> choice;

    if (choice != 1 && choice != 2)
    {
        cout << "\nInvalid choice.\n";
        return;
    }

    if (choice == 1)
    {
        if (withDriver[index])
        {
            int driverIndex = findDriver(rentalDriverIDs[index]);

            if (driverIndex != -1)
                driverBusy[driverIndex] = false;
        }

        withDriver[index] = false;
        rentalDriverIDs[index] = -1;
        driverFees[index] = 0;
    }
    else
    {
        if (!withDriver[index])
        {
            cout << "\nPlease use Assign Driver to Rental "
                 << "to select an available driver.\n";
            return;
        }
    }

    totalCosts[index] =
        baseCosts[index] + driverFees[index] + lateFees[index];

    cout << "\nRental type updated.\n";
}

// ASSIGN DRIVER TO RENTAL
void assignDriver()
{
    int rentalID, driverID;

    cout << "\nEnter Rental ID: ";
    cin >> rentalID;

    int rentalIndex = findRental(rentalID);

    if (rentalIndex == -1)
    {
        cout << "\nRental not found.\n";
        return;
    }

    if (!rentalActive[rentalIndex])
    {
        cout << "\nCannot assign a driver to a completed rental.\n";
        return;
    }

    displayAvailableDrivers();

    cout << "\nEnter Driver ID: ";
    cin >> driverID;

    int driverIndex = findDriver(driverID);

    if (driverIndex == -1 || driverBusy[driverIndex] || driverOnLeave[driverIndex])
    {
        cout << "\nDriver not found or already assigned.\n";
        return;
    }

    // Release the previous driver if there was one.
    if (withDriver[rentalIndex])
    {
        int oldIndex = findDriver(rentalDriverIDs[rentalIndex]);

        if (oldIndex != -1)
            driverBusy[oldIndex] = false;
    }

    rentalDriverIDs[rentalIndex] = driverID;
    withDriver[rentalIndex] = true;

    driverBusy[driverIndex] = true;

    driverFees[rentalIndex] =
        DRIVER_FEE_PER_DAY * rentalDays[rentalIndex];

    totalCosts[rentalIndex] =
        baseCosts[rentalIndex] +
        driverFees[rentalIndex] +
        lateFees[rentalIndex];

    unpaidBalance[rentalIndex] =
        totalCosts[rentalIndex] - amountPaid[rentalIndex];

    cout << "\nDriver assigned successfully!\n";
    cout << "Driver: " << driverNames[driverIndex] << endl;
    cout << "Driver Fee: P" << driverFees[rentalIndex] << endl;
}

// MAIN MENU 4: REPORTS AND INCOME
void reportsAndIncome()
{
    int choice;

    do
    {
        cout << "\n========== REPORTS AND INCOME ==========\n";
        cout << "1. Display Daily Income\n";
        cout << "2. Display Total Income\n";
        cout << "3. Display Driver Fee Income\n";
        cout << "4. Display Late Return Fee Income\n";
        cout << "5. Display Total Rental Transactions\n";
        cout << "6. Back to Main Menu\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1: displayDailyIncome(); break;
            case 2: displayTotalIncome(); break;
            case 3: displayDriverFeeIncome(); break;
            case 4: displayLateFeeIncome(); break;
            case 5: displayTotalTransactions(); break;
            case 6: break;
            default: cout << "\nInvalid choice.\n";
        }

    } while (choice != 6);
}

// DAILY INCOME
void displayDailyIncome()
{
    int day;
    double income = 0;

    cout << "\nEnter Day Number (1-31): ";
    cin >> day;

    if (day < 1 || day > 31)
    {
        cout << "\nInvalid day number.\n";
        return;
    }

    for (int i = 0; i < paymentLogCount; i++)
    {
        if (paymentLogDays[i] == day)
            income += paymentLogAmounts[i];
    }

    cout << "\nIncome for Day " << day
         << ": P" << fixed << setprecision(2)
         << income << endl;
}

// TOTAL INCOME
void displayTotalIncome()
{
    double income = 0;

    for (int i = 0; i < rentalCount; i++)
    {
        income += amountPaid[i];
    }

    cout << "\n========== TOTAL INCOME ==========\n";
    cout << "Total Payments Received: P"
         << fixed << setprecision(2) << income << endl;
}

// DRIVER FEE INCOME
void displayDriverFeeIncome()
{
    double income = 0;

    for (int i = 0; i < rentalCount; i++)
    {
        if (withDriver[i])
        {
            // Count driver fees only in proportion to payments received.
            double paidRatio = 0;

            if (totalCosts[i] > 0)
                paidRatio = amountPaid[i] / totalCosts[i];

            income += driverFees[i] * paidRatio;
        }
    }

    cout << "\n========== DRIVER FEE INCOME ==========\n";
    cout << "Driver Fee Income Received: P"
         << fixed << setprecision(2) << income << endl;
}

// LATE RETURN FEE INCOME
void displayLateFeeIncome()
{
    double income = 0;

    for (int i = 0; i < rentalCount; i++)
    {
        if (totalCosts[i] > 0)
        {
            double paidRatio = amountPaid[i] / totalCosts[i];
            income += lateFees[i] * paidRatio;
        }
    }

    cout << "\n========== LATE RETURN FEE INCOME ==========\n";
    cout << "Late Fee Income Received: P"
         << fixed << setprecision(2) << income << endl;
}

// TOTAL RENTAL TRANSACTIONS
void displayTotalTransactions()
{
    int active = 0;
    int returned = 0;
    int unpaid = 0;

    for (int i = 0; i < rentalCount; i++)
    {
        if (rentalActive[i])
            active++;
        else
            returned++;

        if (unpaidBalance[i] > 0)
            unpaid++;
    }

    cout << "\n========== RENTAL TRANSACTION REPORT ==========\n";
    cout << "Total Transactions: " << rentalCount << endl;
    cout << "Active Rentals: " << active << endl;
    cout << "Returned Rentals: " << returned << endl;
    cout << "Transactions with Unpaid Balance: "
         << unpaid << endl;
}

// FREE ALL DYNAMIC MEMORY
void freeMemory()
{
    // Cars
    delete[] carIDs;
    delete[] carBrands;
    delete[] carModels;
    delete[] carPlateNumbers;
    delete[] carColors;
    delete[] carYears;
    delete[] carTransmissions;
    delete[] carSeats;
    delete[] carCategories;
    delete[] carPrices;
    delete[] carRented;

    // Customers
    delete[] customerIDs;
    delete[] customerNames;
    delete[] customerContacts;

    // Drivers
    delete[] driverIDs;
    delete[] driverNames;
    delete[] driverContacts;
    delete[] driverBusy;
    delete[] driverOnLeave;

    // Rentals
    delete[] rentalIDs;
    delete[] rentalCarIDs;
    delete[] rentalCustomerIDs;
    delete[] rentalDriverIDs;

    delete[] rentalDays;
    delete[] rentalStartDates;
    delete[] expectedReturnDates;
    delete[] rentalStarted;
    delete[] actualDays;
    delete[] lateDays;

    delete[] baseCosts;
    delete[] driverFees;
    delete[] lateFees;
    delete[] totalCosts;
    delete[] amountPaid;
    delete[] unpaidBalance;

    delete[] paymentDay;
    delete[] paymentLogRentalIDs;
    delete[] paymentLogDays;
    delete[] paymentLogAmounts;

    delete[] withDriver;
    delete[] rentalActive;
    delete[] paymentRecorded;
}