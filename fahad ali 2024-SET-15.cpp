
#include <iostream>
#include <vector>
#include <string>
using namespace std;
class Flight {
protected:
    string id;
    int capacity;

public:
    Flight(string id, int capacity) {
        this->id = id;
        this->capacity = capacity;
    }

    string getId() {
        return id;
    }

    int getCapacity() {
        return capacity;
    }

    virtual string calculateRoute() = 0;

    void bookSeat() {
        cout << "Seat booked successfully.\n";
    }

    void cancelBooking() {
        cout << "Booking cancelled.\n";
    }
};

// ---------------- Derived Flights ----------------
class DomesticFlight : public Flight {
public:
    DomesticFlight(string id, int capacity)
        : Flight(id, capacity) {}

    string calculateRoute() override {
        return "Domestic Route";
    }
};

class InternationalFlight : public Flight {
public:
    InternationalFlight(string id, int capacity)
        : Flight(id, capacity) {}

    string calculateRoute() override {
        return "International Route";
    }
};

class CharterFlight : public Flight {
private:
    string charterType;

public:
    CharterFlight(string id, int capacity, string type)
        : Flight(id, capacity) {
        charterType = type;
    }

    string getCharterType() {
        return charterType;
    }

    string calculateRoute() override {
        return "Charter Route";
    }
};

// ---------------- Passenger ----------------
class Passenger {
protected:
    string name;
    string passengerId;

public:
    Passenger(string name, string passengerId) {
        this->name = name;
        this->passengerId = passengerId;
    }

    string getName() {
        return name;
    }

    string getPassengerId() {
        return passengerId;
    }
};

// ---------------- Passenger Types ----------------
class Economy : public Passenger {
public:
    Economy(string name, string id)
        : Passenger(name, id) {}
};

class Business : public Passenger {
public:
    Business(string name, string id)
        : Passenger(name, id) {}
};

class FirstClass : public Passenger {
private:
    double price;

public:
    FirstClass(string name, string id, double price)
        : Passenger(name, id) {
        this->price = price;
    }

    double getPrice() {
        return price;
    }
};

// ---------------- Ticket ----------------
class Ticket {
private:
    string ticketId;
    double price;

public:
    Ticket(string id, double price) {
        ticketId = id;
        this->price = price;
    }

    string getTicketId() {
        return ticketId;
    }

    double getPrice() {
        return price;
    }
};

// ---------------- Airline ----------------
class Airline {
private:
    string name;
    vector<Flight*> flights;

public:
    Airline(string name) {
        this->name = name;
    }

    void addFlight(Flight* flight) {
        flights.push_back(flight);
    }

    vector<Flight*> getFlights() {
        return flights;
    }
};

// ---------------- Exceptions ----------------
class InvalidFlightException {
private:
    string id;

public:
    InvalidFlightException(string id) {
        this->id = id;
    }

    string getId() {
        return id;
    }
};

class SeatNotAvailableException {
private:
    string ticket;
    double price;

public:
    SeatNotAvailableException(string ticket, double price) {
        this->ticket = ticket;
        this->price = price;
    }

    string getTicket() {
        return ticket;
    }

    double getPrice() {
        return price;
    }
};

// ---------------- Main Function ----------------
int main() {
    Airline airline("PIA");

    DomesticFlight d1("D101", 100);
    InternationalFlight i1("I201", 200);
    CharterFlight c1("C301", 50, "VIP");

    airline.addFlight(&d1);
    airline.addFlight(&i1);
    airline.addFlight(&c1);

    Economy p1("Ali", "P001");
    FirstClass p2("Ahmed", "P002", 50000);

    Ticket t1("T101", 15000);

    cout << "Passenger: " << p1.getName() << endl;
    cout << "Ticket Price: " << t1.getPrice() << endl;
    cout << "Flight Route: " << d1.calculateRoute() << endl;

    return 0;
}
    