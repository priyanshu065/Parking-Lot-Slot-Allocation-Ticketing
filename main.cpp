
#include <iostream>
#include <string>
#include <ctime>
using namespace std;

// Slot class
class Slot {
private:
    int slotID;
    string vehicleType;
    bool isOccupied;
    const double hourlyRate;

public:
    static int totalFreeSlots;
    static int totalSlots;

    // Parameterized constructor
    Slot(int id, string type, double rate)
        : slotID(id),
          vehicleType(type),
          isOccupied(false),
          hourlyRate(rate) {

        totalFreeSlots++;
        totalSlots++;
    }

    // Getter functions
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

    // Park a vehicle
    void park() {
        if (isOccupied) {
            cout << "Slot is already occupied!\n";
            return;
        }

        isOccupied = true;
        totalFreeSlots--;
    }

    // Release a slot
    void release() {
        if (!isOccupied) {
            cout << "Slot is already free!\n";
            return;
        }

        isOccupied = false;
        totalFreeSlots++;
    }

    // Display slot details
    void display() const {
        cout << "Slot ID: " << slotID
             << " | Type: " << vehicleType
             << " | Status: "
             << (isOccupied ? "Occupied" : "Free")
             << " | Rate: Rs." << hourlyRate << "/hour\n";
    }
};

// Initialize static members
int Slot::totalFreeSlots = 0;
int Slot::totalSlots = 0;


// Ticket class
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

// Floor class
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

    // Find and allocate a free slot
    bool allocateSlot(string type, int &slotID,
                      double &rate) {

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

    // Release an occupied slot
    void releaseSlot(int id) {

        for (int i = 0; i < 5; i++) {

            if (slots[i].getSlotID() == id &&
                !slots[i].isFree()) {

                slots[i].release();
                return;
            }
        }
    }

    // Display all slots on this floor
    void displayFloor() const {

        cout << "\n----- Floor "
             << floorNumber << " -----\n";

        for (int i = 0; i < 5; i++) {
            slots[i].display();
        }
    }

    int getFloorNumber() const {
        return floorNumber;
    }
};


// Temporary test main
int main() {

    Floor floor1(1);

    cout << "\nInitial Floor Status:";
    floor1.displayFloor();

    int slotID;
    double rate;

    if (floor1.allocateSlot("2W", slotID, rate)) {
        cout << "\nSlot Allocated: " << slotID;
        cout << "\nHourly Rate: Rs." << rate;
    }

    cout << "\n\nUpdated Floor Status:";
    floor1.displayFloor();

    cout << "\nTotal Slots: " << Slot::totalSlots;
    cout << "\nFree Slots: " << Slot::totalFreeSlots;

    return 0;
}