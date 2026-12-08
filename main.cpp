#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <ctime>
#include <cmath>
#include <iomanip>
#include <algorithm>

using namespace std;

// ================= SLOT CLASS =================

class Slot {
private:
    int slotID;
    string vehicleType;
    bool isOccupied;

    const double hourlyRate;

public:
    static int totalFreeSlots;
    static int totalSlots;

    Slot(int id, string type, double rate)
        : slotID(id), vehicleType(type),
          isOccupied(false), hourlyRate(rate) {

        totalFreeSlots++;
        totalSlots++;
    }

    bool isFree() const {
        return !isOccupied;
    }

    string getVehicleType() const {
        return vehicleType;
    }

    int getSlotID() const {
        return slotID;
    }

    double getHourlyRate() const {
        return hourlyRate;
    }

    void park() {
        isOccupied = true;
        totalFreeSlots--;
    }

    void release() {
        isOccupied = false;
        totalFreeSlots++;
    }

    void display() const {
        cout << "Slot " << slotID << " | "
             << vehicleType << " | "
             << (isOccupied ? "Occupied" : "Free")
             << " | Rate: Rs." << hourlyRate << "/hour\n";
    }
};

int Slot::totalFreeSlots = 0;
int Slot::totalSlots = 0;


// ================= TICKET CLASS =================

class Ticket {
public:
    int ticketID;
    string vehicleNumber;
    int slotID;
    int floorNumber;
    double hourlyRate;
    time_t entryTime;
    bool active;

    Ticket(int id, string number, int slot,
           int floor, double rate) {

        ticketID = id;
        vehicleNumber = number;
        slotID = slot;
        floorNumber = floor;
        hourlyRate = rate;
        entryTime = time(nullptr);
        active = true;
    }

    void display() const {
        cout << "\nTicket ID: " << ticketID;
        cout << "\nVehicle Number: " << vehicleNumber;
        cout << "\nFloor: " << floorNumber;
        cout << "\nSlot ID: " << slotID << endl;
    }
};


// ================= FLOOR CLASS =================

class Floor {
private:
    int floorNumber;
    Slot slots[5];

public:
    Floor(int number)
        : floorNumber(number),
          slots{
              Slot(number * 100 + 1, "2W", 20),
              Slot(number * 100 + 2, "2W", 20),
              Slot(number * 100 + 3, "2W", 20),
              Slot(number * 100 + 4, "4W", 50),
              Slot(number * 100 + 5, "4W", 50)
          } {
    }

    bool allocateSlot(string type, int &slotID,
                      double &rate) {

        // Search slots in order: nearest free slot first
        for (int i = 0; i < 5; i++) {

            if (slots[i].isFree() &&
                slots[i].getVehicleType() == type) {

                slots[i].park();

                slotID = slots[i].getSlotID();
                rate = slots[i].getHourlyRate();

                return true;
            }
        }

        return false;
    }

    void releaseSlot(int id) {
        for (int i = 0; i < 5; i++) {

            if (slots[i].getSlotID() == id &&
                !slots[i].isFree()) {

                slots[i].release();
                return;
            }
        }
    }

    void displayFloor() const {
        cout << "\n----- Floor " << floorNumber << " -----\n";

        for (int i = 0; i < 5; i++) {
            slots[i].display();
        }
    }

    int getFloorNumber() const {
        return floorNumber;
    }
};


// ================= PARKING LOT CLASS =================

class ParkingLot {
private:
    Floor floors[2];
    vector<Ticket> tickets;

    int nextTicketID;
    double dailyCollection;
    int totalVehiclesExited;

public:
    ParkingLot()
        : floors{Floor(1), Floor(2)},
          nextTicketID(1001),
          dailyCollection(0),
          totalVehiclesExited(0) {

        cout << "\nParking System Initialized!\n";
    }

    // Static member function
    static double getOccupancyPercentage() {

        if (Slot::totalSlots == 0)
            return 0;

        int occupied = Slot::totalSlots -
                       Slot::totalFreeSlots;

        return (occupied * 100.0) / Slot::totalSlots;
    }

    // Vehicle entry
    void vehicleEntry() {

        string number;
        int choice;

        cout << "\nEnter Vehicle Number: ";
        cin >> number;

        cout << "\n1. Two Wheeler";
        cout << "\n2. Four Wheeler";
        cout << "\nSelect Vehicle Type: ";
        cin >> choice;

        string type;

        if (choice == 1)
            type = "2W";
        else if (choice == 2)
            type = "4W";
        else {
            cout << "Invalid vehicle type!\n";
            return;
        }

        int slotID = -1;
        double rate = 0;
        bool allocated = false;
        int floorNumber = 0;

        // Find nearest available slot across floors
        for (int i = 0; i < 2; i++) {

            if (floors[i].allocateSlot(type, slotID, rate)) {

                allocated = true;
                floorNumber = floors[i].getFloorNumber();
                break;
            }
        }

        if (!allocated) {
            cout << "\nSorry! No suitable slot available.\n";
            return;
        }

        // Generate ticket
        Ticket newTicket(nextTicketID++, number,
                         slotID, floorNumber, rate);

        newTicket.display();

        tickets.push_back(newTicket);

        cout << "\nVehicle Parked Successfully!\n";
    }

    // Vehicle exit
    void vehicleExit() {

        int id;

        cout << "\nEnter Ticket ID: ";
        cin >> id;

        for (int i = 0; i < (int)tickets.size(); i++) {

            if (tickets[i].ticketID == id &&
                tickets[i].active) {

                time_t exitTime = time(nullptr);

                double seconds = difftime(
                    exitTime, tickets[i].entryTime
                );

                // Minimum one hour charge
                int hours = max(1,
                    (int)ceil(seconds / 3600.0));

                double fee = hours * tickets[i].hourlyRate;

                cout << "\n========== PARKING BILL ==========\n";
                cout << "Vehicle: " << tickets[i].vehicleNumber;
                cout << "\nParking Duration: " << hours << " hour(s)";
                cout << "\nHourly Rate: Rs." << tickets[i].hourlyRate;
                cout << "\nTotal Fee: Rs." << fee;
                cout << "\n==================================\n";

                // Release the slot
                for (int j = 0; j < 2; j++) {

                    if (floors[j].getFloorNumber() ==
                        tickets[i].floorNumber) {

                        floors[j].releaseSlot(tickets[i].slotID);
                        break;
                    }
                }

                tickets[i].active = false;

                dailyCollection += fee;
                totalVehiclesExited++;

                cout << "\nVehicle Exited Successfully!\n";

                return;
            }
        }

        cout << "\nInvalid or already used Ticket ID!\n";
    }

    // Display parking status
    void displayStatus() const {

        cout << "\n========== PARKING STATUS ==========\n";

        for (int i = 0; i < 2; i++) {
            floors[i].displayFloor();
        }
    }

    // Occupancy report
    void occupancyReport() const {

        cout << "\n========== OCCUPANCY REPORT ==========\n";

        cout << "Total Slots: " << Slot::totalSlots;
        cout << "\nFree Slots: " << Slot::totalFreeSlots;

        cout << "\nOccupied Slots: "
             << Slot::totalSlots - Slot::totalFreeSlots;

        cout << fixed << setprecision(2);

        cout << "\nOccupancy Percentage: "
             << getOccupancyPercentage() << "%";

        cout << "\n======================================\n";
    }

    // Save collection to file
    void saveCollection() const {

        ofstream file("collection.txt", ios::app);

        if (!file) {
            cout << "Unable to open collection file!\n";
            return;
        }

        time_t now = time(nullptr);
        tm *localTime = localtime(&now);

        file << "\nDate: "
             << put_time(localTime, "%d-%m-%Y");

        file << "\nTotal Vehicles: " << totalVehiclesExited;

        file << "\nTotal Collection: Rs."
             << dailyCollection;

        file << "\n------------------------------\n";

        file.close();

        cout << "\nCollection saved successfully!\n";
    }

    // Destructor
    ~ParkingLot() {
        cout << "\nParking System Closed.\n";
    }
};


// ================= MAIN FUNCTION =================

int main() {

    ParkingLot parking;

    int choice;

    do {

        cout << "\n\n====================================";
        cout << "\n    PARKING LOT MANAGEMENT SYSTEM";
        cout << "\n====================================";

        cout << "\n1. Vehicle Entry";
        cout << "\n2. Vehicle Exit";
        cout << "\n3. Display Parking Status";
        cout << "\n4. Occupancy Report";
        cout << "\n5. Save Daily Collection";
        cout << "\n6. Exit";

        cout << "\n\nEnter Your Choice: ";
        cin >> choice;

        switch (choice) {

            case 1:
                parking.vehicleEntry();
                break;

            case 2:
                parking.vehicleExit();
                break;

            case 3:
                parking.displayStatus();
                break;

            case 4:
                parking.occupancyReport();
                break;

            case 5:
                parking.saveCollection();
                break;

            case 6:
                cout << "\nThank you for using our system!\n";
                break;

            default:
                cout << "\nInvalid Choice! Try Again.\n";
        }

    } while (choice != 6);

    return 0;
}