#include <iostream>
#include <vector>
#include <string>
using namespace std;

class Airport {
private:
    string code;
    string city;

public:
    Airport() {}

    Airport(string c, string ct) {
        code = c;
        city = ct;
    }

    string getCode() const { return code; }
    string getCity() const { return city; }

    void display() const {
        cout << code << " - " << city << endl;
    }
};

class Aircraft {
private:
    string model;
    int totalSeats;
    int bookedSeats;

public:
    Aircraft() {
        model = "Unknown";
        totalSeats = 0;
        bookedSeats = 0;
    }

    Aircraft(string m, int seats) {
        model = m;
        totalSeats = seats;
        bookedSeats = 0;
    }

    int getAvailableSeats() const {
        return totalSeats - bookedSeats;
    }

    bool bookSeat() {
        if (bookedSeats < totalSeats) {
            bookedSeats++;
            return true;
        }
        return false;
    }

    void cancelSeat() {
        if (bookedSeats > 0) bookedSeats--;
    }

    void display() const {
        cout << "Aircraft Model: " << model 
             << " | Total Seats: " << totalSeats
             << " | Available: " << getAvailableSeats() << endl;
    }
};


class Flight {
private:
    string flightID;
    Airport source;
    Airport destination;
    string departureTime;
    int price;
    Aircraft aircraft;

public:
    Flight() {}

    Flight(string id, Airport s, Airport d, string time, int price, Aircraft a)
    : flightID(id), source(s), destination(d), departureTime(time), price(price), aircraft(a) {}

    string getID() const { return flightID; }
    Airport getSource() const { return source; }
    Airport getDestination() const { return destination; }
    int getPrice() const { return price; }
    int getAvailableSeats() const { return aircraft.getAvailableSeats(); }

    bool bookSeat() {
        return aircraft.bookSeat();
    }

    void cancelSeat() {
        aircraft.cancelSeat();
    }

    void display() const {
        cout << "\nFlight ID: " << flightID
             << "\nFrom: "; source.display();
        cout << "To: "; destination.display();
        cout << "Departure: " << departureTime
             << "\nPrice: ₹" << price
             << "\nAvailable Seats: " << aircraft.getAvailableSeats()
             << "\n--------------------------------------\n";
    }
};

class Passenger {
private:
    string name;
    int age;

public:
    Passenger() {}

    Passenger(string n, int a) {
        name = n;
        age = a;
    }

    string getName() const { return name; }
    int getAge() const { return age; }
};

class Booking {
private:
    string bookingID;
    Passenger passenger;
    Flight flight;

public:
    Booking() {}

    Booking(string id, Passenger p, Flight f)
    : bookingID(id), passenger(p), flight(f) {}

    string getID() const { return bookingID; }

    void display() const {
        cout << "\n=== BOOKING CONFIRMED ===\n";
        cout << "Booking ID: " << bookingID << endl;
        cout << "Passenger: " << passenger.getName() << " (" << passenger.getAge() << ")" << endl;
        cout << "Flight: " << flight.getID() << endl;
    }
};


class ReservationSystem {
private:
    vector<Flight> flights;
    vector<Booking> bookings;
    int bookingCounter = 1;

public:
    ReservationSystem() {
        flights.push_back(
            Flight("AI203",
                   Airport("DEL", "New Delhi"),
                   Airport("BOM", "Mumbai"),
                   "06:00 AM",
                   5000,
                   Aircraft("Airbus A320", 10))
        );

        flights.push_back(
            Flight("AI404",
                   Airport("BLR", "Bangalore"),
                   Airport("DEL", "New Delhi"),
                   "09:30 AM",
                   6500,
                   Aircraft("Boeing 737", 8))
        );
    }

    void showFlights() {
        cout << "\n=== ALL AVAILABLE FLIGHTS ===\n";
        for (auto &f : flights) {
            f.display();
        }
    }

    void searchFlight(string src, string dest) {
        cout << "\n=== SEARCH RESULTS ===\n";
        bool found = false;

        for (auto &f : flights) {
            if (f.getSource().getCity() == src && f.getDestination().getCity() == dest) {
                f.display();
                found = true;
            }
        }

        if (!found)
            cout << "No flights found.\n";
    }

    void bookFlight(string flightID) {
        for (auto &f : flights) {
            if (f.getID() == flightID) {
                if (f.getAvailableSeats() == 0) {
                    cout << "No seats available!\n";
                    return;
                }

                string name;
                int age;
                cout << "Enter Passenger Name: ";
                cin >> name;
                cout << "Enter Age: ";
                cin >> age;

                Passenger p(name, age);

                if (f.bookSeat()) {
                    string bID = "BKG" + to_string(bookingCounter++);
                    Booking b(bID, p, f);
                    bookings.push_back(b);

                    b.display();
                } else {
                    cout << "Booking failed.\n";
                }
                return;
            }
        }
        cout << "Flight not found.\n";
    }

    void cancelBooking(string bookingID) {
        for (int i = 0; i < bookings.size(); i++) {
            if (bookings[i].getID() == bookingID) {
                cout << "Booking " << bookingID << " cancelled.\n";
                bookings.erase(bookings.begin() + i);
                return;
            }
        }
        cout << "No booking found.\n";
    }
};




int main() {
    ReservationSystem system;
    int choice;

    while (true) {
        cout << "\n====== FLIGHT RESERVATION SYSTEM ======\n";
        cout << "1. View All Flights\n";
        cout << "2. Search Flight\n";
        cout << "3. Book Flight\n";
        cout << "4. Cancel Booking\n";
        cout << "5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        if (choice == 1) {
            system.showFlights();
        }
        else if (choice == 2) {
            string s, d;
            cout << "Source City: ";
            cin >> s;
            cout << "Destination City: ";
            cin >> d;
            system.searchFlight(s, d);
        }
        else if (choice == 3) {
            string id;
            cout << "Enter Flight ID: ";
            cin >> id;
            system.bookFlight(id);
        }
        else if (choice == 4) {
            string id;
            cout << "Enter Booking ID: ";
            cin >> id;
            system.cancelBooking(id);
        }
        else if (choice == 5) {
            cout << "Thank you for using the system!\n";
            break;
        }
        else {
            cout << "Invalid option.\n";
        }
    }

    return 0;
}