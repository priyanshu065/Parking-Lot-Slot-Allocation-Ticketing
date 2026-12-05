
#include <iostream>
#include <string>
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

// Temporary test main
int main() {
    Slot s1(101, "2W", 20);
    Slot s2(102, "4W", 50);

    s1.display();
    s2.display();

    cout << "\nTotal Slots: " << Slot::totalSlots;
    cout << "\nFree Slots: " << Slot::totalFreeSlots;

    return 0;
}
