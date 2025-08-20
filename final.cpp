#include <iostream>
#include <vector>
#include <string>
#include <limits>
#include <fstream>
#include <conio.h>
#include <stdexcept>
#include <cstdlib>
using namespace std;

// forward declaration of classes
class FlightManager;
class Flight;
class Admin;
class PassengerManager;
class Passenger;
class Baggage;
class Feedback;
class Complain;

bool checkOnlyNumber(string num)
{
    for (char c : num)
    {
        if (c < '0' || c > '9')
        {
            return false;
        }
    }
    return true;
}

void pressanykeytocontinue()
{
    cout << "\nPRESS ANY KEY TO CONTINUE: ";
    _getch();
    cout << "\n\n\n";
}

class Baggage
{
    double total;
    vector<double> weigth;
    int number;

protected:
public:
    Baggage() : number(0), total(0) // default
    {
    }
    ~Baggage()
    {
    }

    void addBaggage()
    {
        int num = -1;
        double temp;
        cout << "MAX NUMBER OF BAGS: 5" << endl;
        cin >> num;
        try
        {
            if (num < 0 || num > 5)
                throw runtime_error("Invalid choice have been entered!");
        }
        catch (runtime_error &e)
        {
            cout << e.what() << "RE-enter the Number of Baggage" << endl;
            while (true)
            {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');

                cout << "NUMBER OF BAGS: ";
                cin >> num;

                if (num >= 0 && num <= 5)
                    break;
            }
        }

        cout << "MAX WEIGHT PER BAG: 25kg" << endl;

        for (int i = 0; i < num; i++)
        {
            cout << "Enter the weight: ";
            cin >> temp;
            try
            {
                if (temp < 0 || temp > 25)
                    throw runtime_error("Invalid Weight have been entered!");
            }
            catch (runtime_error &e)
            {
                cout << e.what() << " RE-enter the Weight" << endl;
                while (true)
                {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Enter the weight: ";
                    cin >> temp;
                    if (temp >= 0 && temp <= 25)
                        break;
                }
            }

            total += temp;
            weigth.push_back(temp);
            number++;
        }

        cout << "TOTAL WEIGHT OF " << number << " BAGS: " << total << " kg" << endl;
    }
};

class Complain
{
    vector<string> allcomplaints;
    int number;

protected:
public:
    Complain() : number(0) // default
    {
    }
    ~Complain() // destructor
    {
    }
    void addComplaint()
    {
        string temp;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ENTER COMPLAINT: ";
        getline(cin, temp);
        allcomplaints.push_back(temp);
        number++;
    }

    void displayAllComplaints()
    {
        for (int i = 0; i < number; i++)
        {
            cout << i + 1 << ". " << allcomplaints[i] << endl;
        }
        cout << endl;
    }
};

class Feedback
{
    int total, number;

protected:
public:
    Feedback() : total(0), number(0) // default
    {
    }
    ~Feedback() // destructor
    {
    }
    int addFeedback()
    {
        int in = -1;
        cout << "KINDLY PROVIDE VALUABLE FEEDBACK" << endl;
        while (in <= 0 || in > 10) // exception handling
        {
            cout << "SATISFACTION (1 - 10): ";
            cin >> in;
        }
        total += in;
        number++;
        if (in < 5)
        {
            return -1;
        }
        return 1;
    }

    void report()
    {
        cout << "TOTAL FEEDBACKS: " << number << endl;
        if (number > 0)
        {
            cout << "MEAN RATING: " << (int)(total / number) << endl;
        }
        else
        {
            cout << "MEAN RATING: N/A" << endl;
        }
    }
};

class Admin
{
    vector<string> usernames;
    vector<string> passwords;
    int number;

protected:
public:
    Admin() // default
    {
        ifstream usernameFile("username.txt");
        if (!usernameFile.is_open())
        {
            cerr << "Error opening username.txt" << endl;
        }

        ifstream passwordFile("password.txt");
        if (!passwordFile.is_open())
        {
            cerr << "Error opening password.txt" << endl;
        }

        string username;
        while (getline(usernameFile, username))
        {
            usernames.push_back(username);
        }

        string password;
        while (getline(passwordFile, password))
        {
            passwords.push_back(password);
        }

        usernameFile.close();
        passwordFile.close();

        if (usernames.size() != passwords.size())
        {
            cerr << "Error: Number of usernames does not match number of passwords" << endl;
        }
        number = static_cast<int>(usernames.size());

    }
    ~Admin() // destructor
    {
    }
  

    bool signin()
    {
        string user, pass;
        cout << "ENTER USERNAME: ";
        cin >> user;
        for (int i = 0; i < number; i++)
        {
            if (user == usernames[i])
            {
                cout << "ENTER PASSWORD: ";
                cin >> pass;
                if (pass == passwords[i])
                {
                    return true;
                }
                else
                {
                    cout << "Wrong Password!" << endl;
                    return false;
                }
            }
        }
        cout << "Wrong username!" << endl;
        return false;
    }
};

class Passenger // single passenger info
{
    int age, loyaltyPoints;
    // double
    char gender;
    string passengerID, firstName, lastName, cnic, passport, phoneNumber, address, flight, ticketClass;
    // bool

    Baggage baggageInfo;

protected:
public:
    Passenger() // default
    {
    }
    // id, fname,lname, gender(m/f), age, cnic#, passport, phone_num, address, flightBook, ticketclass, loyalty
    Passenger(string id, string fname, string lname, char gen, int a, string nic, string pass, string num, string add, string f, string tc, int pts) : passengerID(id), firstName(fname), lastName(lname), gender(gen), age(a), cnic(nic), phoneNumber(num), address(add), flight(f), ticketClass(tc), loyaltyPoints(pts), passport(pass) // parameterised
    {
    }
    ~Passenger() // destructor
    {
    }
    // setters
    // void set(type a) { = a;}
    void setLoyaltyPoints(int i) { loyaltyPoints = i; }
    void setFlight(string c) { flight = c; }
    void setTicketClass(int i)
    {
        if (i == 1)
        {
            ticketClass = "Economy";
        }
        if (i == 2)
        {
            ticketClass = "Business";
        }
        if (i == 3)
        {
            ticketClass = "First Class";
        }
    }

    // getters
    // type get() { return ;}
    string getFlight() { return flight; }
    int getLoyaltyPoints() { return loyaltyPoints; }

    // methods
    friend class PassengerManager;
    friend istream &operator>>(istream &is, Passenger &newpassenger);

    void addBaggage()
    {
        baggageInfo.addBaggage();
    }

    void loungeAccess()
    {
        if (ticketClass == "Economy")
        {
            cout << "NO LOUNGE ACCESS" << endl;
        }
        else if (ticketClass == "Business")
        {
            cout << "BUSINESS LOUNGE ACCESS" << endl;
        }
        else if (ticketClass == "First Class")
        {
            cout << "FIRST CLASS LOUNGE ACCESS" << endl;
        }
    }
};

class PassengerManager // manage all the existing passengers
{
    int numPassengers;
    vector<Passenger> passengers;

protected:
public:
    PassengerManager() : numPassengers(3) // default
    {
        passengers.push_back(Passenger("0730", "Muhammad", "Ali", 'M', 19, "1234512345123", "123451234512", "12345123451", "Fast University Karachi", "", "", 0));
        passengers.push_back(Passenger("0877", "Ali", "Ahmed", 'M', 20, "1234512345123", "123451234512", "12345123451", "Fast University Karachi", "", "", 0));
        passengers.push_back(Passenger("0608", "Ayan", "Hussain", 'M', 18, "1234512345123", "123451234512", "12345123451", "Fast University Karachi", "", "", 0));
    }

    ~PassengerManager()
    {
    }

    friend class Airport;

    friend istream &operator>>(istream &is, Passenger &newpassenger)
    {
        cout << "ENTER UNIQUE PASSESGER ID: ";
        is >> newpassenger.passengerID;
        cout << "ENTER FIRST NAME: ";
        is >> newpassenger.firstName;
        cout << "ENTER LAST NAME: ";
        is >> newpassenger.lastName;
        cout << "ENTER GENDER(M/F): ";
        is >> newpassenger.gender;
        try
        {
            if (newpassenger.gender != 'M' && newpassenger.gender != 'F')
                throw runtime_error("Invalid Letter entered!\n");
        }
        catch (runtime_error &e)
        {
            cout << e.what() << "RE-ENTER: " << endl;
            while (newpassenger.gender != 'M' && newpassenger.gender != 'F')
            {
                is >> newpassenger.gender;
            }
        }
        cout << "ENTER AGE: ";
        is >> newpassenger.age;
        try
        {
            if (newpassenger.age < 18)
                throw runtime_error("Invalid Age entered!\n");
        }
        catch (runtime_error &e)
        {
            cout << e.what() << "RE-ENTER: " << endl;
            while (newpassenger.age < 18)
            {
                is >> newpassenger.age;
            }
        }
        cout << "ENTER CNIC NUMBER (13 digits, without '-'): ";
        is >> newpassenger.cnic;
        while (!checkOnlyNumber(newpassenger.cnic) || newpassenger.cnic.length() != 13)
        {
            cout << "Invalid CNIC. ENTER CNIC NUMBER (13 digits, without '-'): ";
            is >> newpassenger.cnic;
        }
        cout << "ENTER PASSPORT ID (12 digits): ";
        is >> newpassenger.passport;
        while (!checkOnlyNumber(newpassenger.passport) || newpassenger.passport.length() != 12)
        {
            cout << "Invalid passport ID. ENTER PASSPORT ID (12 digits): ";
            is >> newpassenger.passport;
        }
        cout << "ENTER MOBILE NUMBER (11 digits, without '-'): ";
        is >> newpassenger.phoneNumber;
        while (!checkOnlyNumber(newpassenger.phoneNumber) || newpassenger.phoneNumber.length() != 11)
        {
            cout << "Invalid phone number. ENTER MOBILE NUMBER (11 digits, without '-'): ";
            is >> newpassenger.phoneNumber;
        }
        is.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "ENTER HOME ADDRESS: ";
        getline(is >> ws, newpassenger.address);
        return is;
    }

    void addPassenger()
    {

        Passenger newpassenger;
        cout << "ENTER NEW PASSENGER DETAILS" << endl;
        cin >> newpassenger;
        passengers.push_back(newpassenger);
        numPassengers++;
    }

    int passengerExist()
    {
        string id;
        cout << "ENTER PASSENGER ID: ";
        cin >> id;
        for (int i = 0; i < numPassengers; i++)
        {
            if (id == passengers[i].passengerID)
            {
                return i;
            }
        }
        cout << "PASSENGER NOT FOUND" << endl;
        return -1;
    }

    string hasBooked(int i)
    {
        if (passengers[i].flight == "")
        {
            return "";
        }
        return passengers[i].flight;
    }
};

class Flight
{
    string code, destination, airline, day;
    int capacity, booked, gate, basePrice, dateDay, dateMonth, dateYear, time;
    double duration;
    char type, terminal;

protected:
public:
    Flight() // default
    {
    }
    Flight(string c, string d, int dd, int dm, int dy, char t, int cap, int book, string des, int flighttime, double dur, string air, int price, char ter, int ga) : code(c), type(t), capacity(cap), booked(book), destination(des), airline(air), basePrice(price), terminal(ter), gate(ga), day(d), dateDay(dd), dateMonth(dm), dateYear(dy), duration(dur), time(flighttime) // parameterised
    {
    }
    ~Flight() // destructor
    {
    }
    int getPrice() { return basePrice; }
    string getFlightCode() { return code; }

    // methods
    friend class FlightManager;

    void display()
    {
        displayRemove();
        cout << "BASE PRICE:" << basePrice << endl;
        cout << "CAPACITY: " << capacity << endl;
        cout << "TERMINAL: " << terminal << endl;
        cout << "GATE NUMBER: " << gate << endl;
    }

    void displayRemove()
    {
        cout << "FLIGHT INFO" << endl;
        cout << "TYPE: ";
        if (type == 'I')
        {
            cout << "International" << endl;
        }
        else if (type == 'D')
        {
            cout << "Domestic" << endl;
        }
        cout << "AIRLINE: " << airline << endl;
        cout << "DESTINATION: " << destination << endl;
        cout << "DAY: " << day << endl;
        cout << "DATE: " << dateDay << "/" << dateMonth << "/" << dateYear << endl;
        cout << "TIME: " << time << " HRS" << endl;
        cout << "DURATION: " << duration << " HRS" << endl;
        cout << "REMAINING SEATS: " << capacity - booked << endl;
    }

    void updateInfo()
    {
        int op = -1;
        cout << "1. NUMBER OF SEATS BOOKED" << endl;
        cout << "2. TERMINAL CODE" << endl;
        cout << "3. GATE NUMBER" << endl;
        cout << "4. BASE PRICE" << endl;
        cout << "5. EXIT" << endl;
        while (op < 1 || op > 5)
        {
            cout << "ENTER OPTION: ";
            cin >> op;
        }
        switch (op)
        {
        case 1:
            booked = -1;
            while (booked <= 0 || booked > capacity)
            {
                cout << "ENTER NUMBER OF SEATS BOOKED: ";
                cin >> booked;
            }
            break;
        case 2:
            cout << "ENTER TERMINAL CODE: ";
            cin >> terminal;
            break;
        case 3:
            gate = -1;
            while (gate <= 0)
            {
                cout << "ENTER GATE NUMBER: ";
                cin >> gate;
            }
            break;
        case 4:
            basePrice = -1;
            while (basePrice <= 0)
            {
                cout << "ENTER BASE PRICE: ";
                cin >> basePrice;
            }
            break;
        }
    }

    void book()
    {
        booked++;
    }

    void cancel()
    {
        booked--;
    }

    void terminalgate()
    {
        cout << "TERMINAL: " << terminal << endl;
        cout << "GATE NUMBER: " << gate << endl;
    }
};

class FlightManager
{
    int numFlights;
    vector<Flight> flights;

protected:
public:
    FlightManager() : numFlights(14) // default
    {
        flights.push_back(Flight("PK123", "Monday", 15, 5, 2024, 'D', 150, 50, "Islamabad", 1200, 2.5, "PIA", 20000, 'A', 3));
        flights.push_back(Flight("PK456", "Tuesday", 20, 5, 2024, 'D', 200, 100, "Lahore", 1430, 1.5, "SereneAir", 16000, 'B', 7));
        flights.push_back(Flight("PK789", "Wednesday", 25, 5, 2024, 'D', 180, 80, "Quetta", 1100, 3.0, "AirBlue", 15500, 'C', 5));
        flights.push_back(Flight("PK101", "Thursday", 30, 5, 2024, 'D', 170, 70, "Multan", 1330, 2.0, "ShaheenAir", 12200, 'D', 2));
        flights.push_back(Flight("PK202", "Friday", 5, 6, 2024, 'D', 190, 90, "Peshawar", 1215, 2.2, "PakistanAir", 18000, 'E', 9));
        flights.push_back(Flight("PK303", "Saturday", 7, 6, 2024, 'D', 210, 70, "Sukkur", 1100, 2.0, "AirSial", 9000, 'F', 12));
        flights.push_back(Flight("PK404", "Sunday", 8, 6, 2024, 'D', 230, 80, "Gwadar", 1400, 1.5, "PIA", 6000, 'G', 15));

        // 7 instances for international flights
        flights.push_back(Flight("INTL001", "Monday", 10, 5, 2024, 'I', 200, 50, "Dubai", 1000, 3.5, "Emirates", 40000, 'I', 4));
        flights.push_back(Flight("INTL002", "Tuesday", 17, 5, 2024, 'I', 180, 80, "London", 1400, 8.0, "British Airways", 60000, 'J', 8));
        flights.push_back(Flight("INTL003", "Wednesday", 22, 5, 2024, 'I', 170, 90, "New York", 1130, 12.0, "Delta Air Lines", 80000, 'K', 12));
        flights.push_back(Flight("INTL004", "Thursday", 27, 5, 2024, 'I', 190, 60, "Tokyo", 1530, 10.5, "Japan Airlines", 75000, 'L', 16));
        flights.push_back(Flight("INTL005", "Friday", 2, 6, 2024, 'I', 220, 100, "Singapore", 1245, 7.5, "Singapore Airlines", 55000, 'M', 20));
        flights.push_back(Flight("INTL006", "Saturday", 7, 6, 2024, 'I', 210, 70, "Hong Kong", 1100, 5.0, "Cathay Pacific", 68000, 'N', 22));
        flights.push_back(Flight("INTL007", "Sunday", 8, 6, 2024, 'I', 230, 80, "Sydney", 1400, 11.5, "Qantas Airways", 85000, 'O', 25));
    }

    ~FlightManager() // destructor
    {
    }

    friend class Airport;

    void addFlight()
    {
        string code, destination, airline, day;
        char type = 'X', terminal;
        int capacity = -1, booked = -1, gate = -1, price = -1, dd = -1, dm = -1, dy = -1, time = -1;
        string weekdays[7] = {"Monday", "Tuesday", "Wednesday", "Thursday", "Friday", "Saturday", "Sunday"};
        double duration = -1;

        cout << "ENTER FLIGHT CODE: ";
        cin >> code;
        while (type != 'I' && type != 'D')
        {
            cout << "ENTER TYPE(I: INTERNATIONAL, D: DOMESTIC): ";
            cin >> type;
        }
        cout << "ENTER DESTINATION: ";
        cin >> destination;

        int op = -1;
        while (op < 1 || op > 7)
        {
            cout << "ENTER WEEKDAY NUMBER(1:Monday, 7:Sunday): ";
            cin >> op;
        }
        cout << weekdays[op - 1] << endl;
        day = weekdays[op - 1];

        while (dm <= 0 || dm > 12)
        {
            cout << "ENTER MONTH NUMBER(MM): ";
            cin >> dm;
        }
        while (1)
        {
            int max;
            switch (dm)
            {
            case 2: // 28
                max = 28;
                break;
            case 4: // 30
            case 6:
            case 9:
            case 11:
                max = 30;
                break;
            case 1: // 31
            case 3:
            case 5:
            case 7:
            case 8:
            case 10:
            case 12:
                max = 31;
                break;
            }
            cout << "ENTER DATE(DD): ";
            cin >> dd;
            if (dd > 0 && dd <= max)
            {
                break;
            }
        }
        while (dy < 2024)
        {
            cout << "ENTER YEAR(YY): ";
            cin >> dy;
        }
        // time
        while (time < 0 || time >= 2400)
        {
            cout << "ENTER TIME(HHMM 24-HOUR): ";
            cin >> time;
        }

        while (duration <= 0 || duration >= 24)
        {
            cout << "ENTER DURATION HRS: ";
            cin >> duration;
        }

        cout << "ENTER AIRLINE: ";
        cin >> airline;
        while (capacity <= 0)
        {
            cout << "ENTER TOTAL FLIGHT CAPACITY: ";
            cin >> capacity;
        }
        while (booked < 0 || booked > capacity)
        {
            cout << "ENTER NUMBER OF SEATS BOOKED: ";
            cin >> booked;
        }
        while (price <= 0)
        {
            cout << "ENTER BASE PRICE: ";
            cin >> price;
        }
        cout << "ENTER TERMINAL CODE: ";
        cin >> terminal;
        while (gate <= 0)
        {
            cout << "ENTER GATE NUMBER: ";
            cin >> gate;
        }
        // code, day, dateD, dateM, dateY, type, capacity, booked, destination, time, duration, airline name, price, terminal code, gate number
        flights.push_back(Flight(code, day, dd, dm, dy, type, capacity, booked, destination, time, duration, airline, price, terminal, gate));
        numFlights++;
    }

    void removeFlight()
    {
        int op = -1;
        string c;
        cout << "ENTER FLIGHT CODE: ";
        cin >> c;
        int i = findFlight(c);
        if (i < 0)
        {
            return;
        }
        flights[i].displayRemove();
        cout << "CONFIRM BY PRESSING 1: ";
        cin >> op;
        if (op == 1)
        {
            flights.erase(flights.begin() + i);
            numFlights--;
            cout << "FLIGHT REMOVAL COMPLETE" << endl;
            return;
        }
        cout << "FLIGHT REMOVAL ABORTED" << endl;
    }

    int findFlight(string c)
    {
        for (int i = 0; i < numFlights; i++)
        {
            if (flights[i].code == c)
            {
                return i;
            }
        }
        cout << "FLIGHT NOT FOUND" << endl;
        return -1;
    }

    void updateFlightInfo()//polymorphism
    {
        string c;
        cout << "ENTER FLIGHT CODE: ";
        cin >> c;
        int i = findFlight(c);
        if (i < 0)
        {
            return;
        }
        flights[i].updateInfo();
    }

    void display(string c)
    {
        int i = findFlight(c);
        if (i < 0)
        {
            return;
        }
        flights[i].display();
    }

    void display()
    {
        string c;
        cout << "ENTER FLIGHT CODE: ";
        cin >> c;
        int i = findFlight(c);
        if (i < 0)
        {
            return;
        }
        flights[i].display();
    }

    virtual void bookFlight() //Polymorphism
    {
    }

    void displayAllFlights()
    {
        cout << "DOMESTIC" << endl;
        for (int i = 0; i < numFlights; i++)
        {
            if (flights[i].type == 'D')
            {
                cout << i + 1 << ". " << flights[i].destination << endl;
            }
        }
        cout << endl;
        cout << "INTERNATIONAL" << endl;
        for (int i = 0; i < numFlights; i++)
        {
            if (flights[i].type == 'I')
            {
                cout << i + 1 << ". " << flights[i].destination << endl;
            }
        }
    }

    int selectFlight()
    {
        displayAllFlights();
        int op = -1;
        while (op < 1 || op > numFlights)
        {
            cout << "OPTION: ";
            cin >> op;
        }
        return op - 1;
    }
};

class Airport
{
    string name;

    FlightManager *allFlights;       // aggregation
    PassengerManager *allPassengers; // aggregation
    Admin admin;                     // current admin that is accessing this program
    Feedback feedback;
    Complain complain;

protected:
public:
    Airport() // default
    {
    }
    Airport(string n) : name(n) // parameterised
    {
        allFlights = new FlightManager();
        allPassengers = new PassengerManager();
    }
    ~Airport() // destructor
    {
        delete allFlights;
        delete allPassengers;
    }

    void addFlight()
    {
        allFlights->addFlight();
    }

    void removeFlight()
    {
        allFlights->removeFlight();
    }

    void updateFlight()
    {
        allFlights->updateFlightInfo();
    }

    void bookFlight()
    {
        int op = -1;
        string id;
        cout << "1. NEW PASSENGER\n2. EXISTING PASSENGER\n3. EXIT" << endl;

        while (op < 1 || op > 3)
        {
            cout << "OPTION: ";
            cin >> op;
        }
        if (op == 3)
        {
            return;
        }
        if (op == 1)
        {
            allPassengers->addPassenger();
        }
        int i = allPassengers->passengerExist(); // index of passenger
        if (i < 0)
        {
            return;
        }

        op = allFlights->selectFlight(); // index of flight to book
        allFlights->flights[op].display();

        int type = -1;
        cout << "1. ECONOMY\n2. BUSINESS\n3. FIRSTCLASS" << endl;
        while (type <= 0 || type > 3)
        {
            cout << "OPTION: ";
            cin >> type;
        }
        double up = 1;
        if (type == 2)
        {
            up = 1.5;
        }
        if (type == 3)
        {
            up = 3;
        }
        cout << "PRICE: " << allFlights->flights[op].getPrice() * up << " PKR" << endl;
        int redeem = -1;
        if (allPassengers->passengers[i].getLoyaltyPoints() >= 100)
        {
            cout << "PRESS 1 to REDEEM LOYALTY POINTS: ";
            cin >> redeem;
            if (redeem == 1)
            {
                cout << "PRICE: " << allFlights->flights[op].getPrice() * up * 0.8 << " PKR" << endl;
            }
        }

        int conf;
        cout << "PRESS 1 TO CONFIRM: ";
        cin >> conf;
        if (conf != 1)
        {
            return;
        }
        if (redeem == 1)
        {
            cout << "LOYALTY POINTS REDEEMED" << endl;
            allPassengers->passengers[i].setLoyaltyPoints(allPassengers->passengers[i].getLoyaltyPoints() - 100);
        }
        allPassengers->passengers[i].setLoyaltyPoints(allPassengers->passengers[i].getLoyaltyPoints() + static_cast<int>(allFlights->flights[op].getPrice() * up * 0.001));
        allPassengers->passengers[i].setFlight(allFlights->flights[op].getFlightCode());
        allPassengers->passengers[i].setTicketClass(type);
        allFlights->flights[op].book();
        cout << "FLIGHT BOOKED" << endl;

        int feed = feedback.addFeedback();
        if (feed < 0)
        {
            newComplaint();
        }
    }

    void cancelReservation()
    {
        int i = allPassengers->passengerExist(); // index of passenger
        if (i < 0)
        {
            return;
        }
        string flightCode = allPassengers->hasBooked(i);
        if (flightCode == "")
        {
            return;
        }
        int op;
        cout << "PRESS 1 TO CONTINUE: ";
        cin >> op;
        if (op)
        {
            allPassengers->passengers[i].setFlight("");
            int flIndex = allFlights->findFlight(flightCode); // index of flight
            allFlights->flights[flIndex].cancel();
            cout << "BOOKING CANCELLED" << endl;
        }
    }

    void newComplaint()
    {
        complain.addComplaint();
    }

    void generateReport()
    {
        int op = -1;
        cout << "1. VIEW COMPLAINTS\n2. FEEDBACK REPORT\n3. EXIT" << endl;
        while (op <= 0 || op > 3)
        {
            cout << "OPTION: ";
            cin >> op;
        }
        if (op == 3)
        {
            return;
        }
        if (op == 1)
        {
            complain.displayAllComplaints();
        }
        if (op == 2)
        {
            feedback.report();
        }
    }

    void welcomeScreen()
    {
        system("cls");

        cout << "===============================" << endl;
        cout << "        WELCOME TO THE         " << endl;
        cout << "   AIRPORT MANAGEMENT SYSTEM   " << endl;
        cout << "===============================" << endl;
        cout << "Thank you for choosing our airport services." << endl;
        cout << "We are here to make your travel experience enjoyable." << endl;
        cout << "Please explore the available options below." << endl;

        pressanykeytocontinue();
    }
    bool signin()
    {
        int i = 0;
        do
        {
            i = admin.signin();
        } while (!i);
        return i;
    }

    int checkPassenger()
    {
        return allPassengers->passengerExist();
    }

    int printPassengerFlightInfo(int i)
    {
        string fl = allPassengers->passengers[i].getFlight();
        if (fl == "")
        {
            cout << "NO BOOKING" << endl;
            return -1;
        }
        int j = allFlights->findFlight(fl); // index of flight
        if (j < 0)
        {
            cout << "FLIGHT NOT FOUND" << endl;
            return -1;
        }
        allFlights->display(fl);
        return j;
    }

    void addBaggage(int i)
    {
        allPassengers->passengers[i].addBaggage();
    }

    void loungeAccess(int i)
    {
        allPassengers->passengers[i].loungeAccess();
    }

    void getTerminalGate(int i)
    {
        allFlights->flights[i].terminalgate();
    }

    void addFeedback()
    {
        int i = feedback.addFeedback(); // return -1
        if (i < 0)
        {
            newComplaint();
        }
    }
};

int main()
{
    system("COLOR 5f");
    Airport air("JINNAH AIRPORT KARACHI");
    air.welcomeScreen(); // to do, welcome and about us
    while (1)
    {
        int op = -1;
        cout << "1. ADMIN\n2. PASSENGER\n3. EXIT" << endl;
        cout << "OPTION: ";
        cin >> op;
        try
        {
            if (op < 0 || op > 3)
            {
                throw runtime_error("INVALID INPUT!");
            }
        }
        catch (runtime_error &e)
        {
            cout << e.what() << endl;
            while (op <= 0 || op > 3)
            {
                cout << "OPTION: ";
                cin >> op;
            }
        }

        if (op == 3)
        {
            return 0;
        }
        if (op == 1)
        {
            // admin
            if (air.signin() == true)

            {
                while (1)
                {
                    int menu1 = -1;
                    cout << "1. ADD FLIGHT\n2. UPDATE FLIGHT INFO\n3. REMOVE FLIGHT\n4. BOOK FLIGHT\n5. CANCEL FLIGHT\n6. ADD COMPLAINT\n7. GENERATE REPORTS\n8. EXIT" << endl;
                    while (menu1 < 1 || menu1 > 8)
                    {
                        cout << "OPTION: ";
                        cin >> menu1;
                    }
                    if (menu1 == 8)
                    {
                        break;
                    }

                    switch (menu1)
                    {
                    case 1:
                        air.addFlight();
                        pressanykeytocontinue();
                        break;
                    case 2:
                        air.updateFlight();
                        pressanykeytocontinue();
                        break;
                    case 3:
                        air.removeFlight();
                        pressanykeytocontinue();
                        break;
                    case 4:
                        air.bookFlight();
                        pressanykeytocontinue();
                        break;
                    case 5:
                        air.cancelReservation();
                        pressanykeytocontinue();
                        break;
                    case 6:
                        air.newComplaint();
                        pressanykeytocontinue();
                        break;
                    case 7:
                        air.generateReport();
                        pressanykeytocontinue();
                        break;
                    }
                }
            }
        }
        else if (op == 2)
        {
            int i = air.checkPassenger(); // index of passenger
            if (i < 0)
            {
                continue;
            }

            int j = air.printPassengerFlightInfo(i); // flight index
            if (j < 0)
            {
                continue;
            }
            cout << "ARRIVE EARLY: Plan to arrive at the airport well in advance of your flight for security checks and procedures." << endl
                 << "VALID ID: Ensure you have valid government-issued ID like passport or driver's license for travel." << endl
                 << "LIQUID RESTRICTIONS: Adhere to airport's liquid restrictions for hand luggage." << endl
                 << "PACK SMART: Pack belongings neatly, avoiding prohibited items." << endl
                 << "ELECTRONIC DEVICES: Prepare to remove laptops and large devices for separate screening." << endl
                 << "EASY SHOES: Opt for easy-to-remove shoes for security checks." << endl
                 << "FOLLOW INSTRUCTIONS: Obey security personnel and be ready for additional screening." << endl
                 << "PROHIBITED ITEMS: Familiarize with prohibited items list to avoid carrying restricted items." << endl
                 << "STAY VIGILANT: Keep an eye on belongings to prevent theft or tampering." << endl
                 << "REPORT SUSPICIOUS: Report any suspicious behavior or items to authorities immediately." << endl
                 << endl;
            pressanykeytocontinue();

            air.addBaggage(i);
            air.loungeAccess(i);
            air.getTerminalGate(j);
            air.addFeedback();
            pressanykeytocontinue();
        }
    }
}