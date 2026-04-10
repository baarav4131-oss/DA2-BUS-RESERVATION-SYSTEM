#include <iostream>
#include <iomanip>
#include <sstream>
#include <vector>
#include <map>
#include <string>
#include <algorithm>
#include <ctime>
#include <limits>
#include <fstream>

#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif

using namespace std;

namespace C {
    const string RESET     = "\033[0m";
    const string BOLD      = "\033[1m";
    const string DIM       = "\033[2m";
    const string MAGENTA   = "\033[35m";
    const string CYAN      = "\033[36m";
    const string BRED      = "\033[91m";
    const string BGREEN    = "\033[92m";
    const string BYELLOW   = "\033[93m";
    const string BMAGENTA  = "\033[95m";
    const string BCYAN     = "\033[96m";
    const string BWHITE    = "\033[97m";
    const string BLK       = "\033[30m";
    const string WHITE     = "\033[37m";
    const string BG_BLUE   = "\033[44m";
    const string BG_YELLOW = "\033[43m";
    const string BG_RED    = "\033[41m";
    const string BG_GREEN  = "\033[42m";
    const string BG_MAGENTA= "\033[45m";
    const string BG_BLACK  = "\033[40m";
}

void enableColors() {
#ifdef _WIN32
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode))
        SetConsoleMode(hOut, dwMode | 0x0004);
#endif
}

void clearScreen() { cout << "\033[2J\033[H"; }

void pause() {
    cout << "\n" << C::DIM << C::CYAN << "  Press ENTER to continue..." << C::RESET;
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

string centerText(const string& text, int width) {
    int len = (int)text.size();
    if (len >= width) return text;
    int pad = (width - len) / 2;
    return string(pad, ' ') + text + string(width - len - pad, ' ');
}

string generateTicketID() {
    static int counter = 1000;
    counter++;
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    ostringstream ss;
    ss << "YX-" << setw(2) << setfill('0') << now->tm_mon + 1
       << setw(2) << setfill('0') << now->tm_mday << "-" << counter;
    return ss.str();
}

string currentDateTime() {
    time_t t = time(nullptr);
    tm* now = localtime(&t);
    ostringstream ss;
    ss << setw(2) << setfill('0') << now->tm_mday << "/"
       << setw(2) << setfill('0') << now->tm_mon + 1 << "/"
       << now->tm_year + 1900 << "  "
       << setw(2) << setfill('0') << now->tm_hour << ":"
       << setw(2) << setfill('0') << now->tm_min;
    return ss.str();
}

void drawThinLine(int width = 70, const string& color = C::DIM) {
    cout << color;
    for (int i = 0; i < width; i++) cout << '-';
    cout << C::RESET << "\n";
}

void drawThickLine(int width = 70, const string& color = C::CYAN) {
    cout << color;
    for (int i = 0; i < width; i++) cout << '=';
    cout << C::RESET << "\n";
}

void drawBox(const string& title, int width = 70) {
    string edge(width - 4, '=');
    cout << C::BMAGENTA << "  +" << edge << "+\n" << C::RESET;
    cout << C::BMAGENTA << "  |" << C::RESET
         << C::BYELLOW << C::BOLD << centerText(title, width - 4) << C::RESET
         << C::BMAGENTA << "|\n" << C::RESET;
    cout << C::BMAGENTA << "  +" << edge << "+\n" << C::RESET;
}

void printHeader() {
    clearScreen();
    cout << "\n" << C::BMAGENTA
         << "  +==================================================================+\n"
         << "  |                                                                  |\n"
         << "  |" << C::BYELLOW << C::BOLD
         << "        [*]  YATRAEXPRESS -- INDIAN BUS RESERVATIONS  [*]        "
         << C::BMAGENTA << "|\n"
         << "  |" << C::CYAN
         << "             Connecting Cities. Serving Millions.                 "
         << C::BMAGENTA << "|\n"
         << "  |" << C::DIM << C::WHITE
         << centerText("[ " + currentDateTime() + " ]", 66)
         << C::BMAGENTA << "|\n"
         << "  +==================================================================+\n"
         << C::RESET << "\n";
}

// ════════════════════════════════════════════════════
//  CLASS: Route
// ════════════════════════════════════════════════════
class Route {
private:
    string routeID, from, to, departureTime, busType;
    double fare;
    int seatCapacity, totalBookings;
    double totalRevenue;
    vector<bool> seats;   // index 1..seatCapacity; true = booked

public:
    Route() : fare(0), seatCapacity(0), totalBookings(0), totalRevenue(0) {}

    Route(const string& id, const string& f, const string& t,
          double fare, int cap, const string& dep, const string& type)
        : routeID(id), from(f), to(t), fare(fare), seatCapacity(cap),
          seats(cap + 1, false),   // seat 0 unused, seats 1..cap used
          totalBookings(0), totalRevenue(0.0),
          departureTime(dep), busType(type) {}

    string getID()            const { return routeID; }
    string getFrom()          const { return from; }
    string getTo()            const { return to; }
    double getFare()          const { return fare; }
    int    getCapacity()      const { return seatCapacity; }
    int    getTotalBookings() const { return totalBookings; }
    double getTotalRevenue()  const { return totalRevenue; }
    string getDeparture()     const { return departureTime; }
    string getBusType()       const { return busType; }

    int getAvailableSeats() const {
        int c = 0;
        for (int i = 1; i <= seatCapacity; i++) if (!seats[i]) c++;
        return c;
    }

    bool isSeatAvailable(int n) const {
        return (n >= 1 && n <= seatCapacity && !seats[n]);
    }

    bool bookSeat(int n) {
        if (!isSeatAvailable(n)) return false;
        seats[n] = true;
        totalBookings++;
        totalRevenue += fare;
        return true;
    }

    bool releaseSeat(int n) {
        if (n < 1 || n > seatCapacity || !seats[n]) return false;
        seats[n] = false;
        totalBookings--;
        totalRevenue -= fare;
        return true;
    }

    void displaySeatMap() const {
        cout << "\n  " << C::BOLD << C::BYELLOW
             << "SEAT MAP  |  " << from << "  -->  " << to
             << "  |  " << departureTime << C::RESET << "\n\n";
        cout << "  " << C::BG_GREEN << C::BLK << " ## " << C::RESET
             << " = Available    "
             << C::BG_RED << C::BWHITE << " ## " << C::RESET << " = Booked\n\n";
        cout << "  " << C::DIM
             << "  +-----------+\n  |  DRIVER   |\n  +-----------+\n" << C::RESET;
        drawThinLine(46, C::DIM);

        for (int i = 1; i <= seatCapacity; i++) {
            if ((i - 1) % 4 == 0) cout << "  ";
            if (seats[i])
                cout << C::BG_RED   << C::BWHITE << C::BOLD << " " << setw(2) << i << " " << C::RESET;
            else
                cout << C::BG_GREEN << C::BLK   << C::BOLD << " " << setw(2) << i << " " << C::RESET;
            cout << " ";
            if (i % 2 == 0 && i % 4 != 0) cout << "   ";  // aisle gap
            if (i % 4 == 0 || i == seatCapacity) cout << "\n";
        }
        cout << "\n  Available : " << C::BGREEN << getAvailableSeats()
             << C::RESET << "   Booked : " << C::BRED
             << (seatCapacity - getAvailableSeats())
             << C::RESET << "   Total : " << C::BYELLOW << seatCapacity << C::RESET << "\n";
    }
};

// ════════════════════════════════════════════════════
//  CLASS: Ticket
// ════════════════════════════════════════════════════
class Ticket {
private:
    string      ticketID, passengerName, passengerPhone;
    string      routeID, fromCity, toCity;
    string      bookingTime, busType, departure;
    vector<int> seatNumbers;
    double      totalFare;
    bool        cancelled;

public:
    Ticket() : totalFare(0), cancelled(false) {}

    // Normal constructor — sets bookingTime to now
    Ticket(const string& tid, const string& pName, const string& pPhone,
           const string& rID,  const string& f,    const string& t,
           const vector<int>& seats, double fare,
           const string& btype, const string& dep)
        : ticketID(tid), passengerName(pName), passengerPhone(pPhone),
          routeID(rID), fromCity(f), toCity(t),
          seatNumbers(seats), totalFare(fare),
          cancelled(false), busType(btype), departure(dep) {
        bookingTime = currentDateTime();
    }

    // File-restore constructor — uses saved bookingTime
    Ticket(const string& tid, const string& pName, const string& pPhone,
           const string& rID,  const string& f,    const string& t,
           const vector<int>& seats, double fare,
           const string& btype, const string& dep, const string& bkTime)
        : ticketID(tid), passengerName(pName), passengerPhone(pPhone),
          routeID(rID), fromCity(f), toCity(t),
          seatNumbers(seats), totalFare(fare),
          cancelled(false), busType(btype), departure(dep),
          bookingTime(bkTime) {}

    string      getID()       const { return ticketID; }
    string      getRouteID()  const { return routeID; }
    bool        isCancelled() const { return cancelled; }
    vector<int> getSeats()    const { return seatNumbers; }
    double      getFare()     const { return totalFare; }
    // Extra getters used by file save/load
    string      getName()       const { return passengerName; }
    string      getPhone()      const { return passengerPhone; }
    string      getFromCity()   const { return fromCity; }
    string      getToCity()     const { return toCity; }
    string      getBusType()    const { return busType; }
    string      getDeparture()  const { return departure; }
    string      getBookingTime()const { return bookingTime; }
    void        cancel()              { cancelled = true; }

    void printCompact() const {
        string sc = cancelled ? C::BRED   : C::BGREEN;
        string st = cancelled ? "CANCELLED" : "CONFIRMED";
        cout << "  "
             << C::BCYAN    << left << setw(18) << ticketID
             << C::BWHITE   << setw(20) << passengerName
             << C::BYELLOW  << setw(8)  << routeID
             << C::CYAN     << setw(12) << fromCity << "-> " << setw(12) << toCity
             << C::RESET    << "  Seat(s): " << C::BMAGENTA;
        for (int s : seatNumbers) cout << s << " ";
        cout << C::RESET << "  Rs." << C::BGREEN << (int)totalFare
             << C::RESET << "  " << sc << "[" << st << "]" << C::RESET << "\n";
    }

    void printTicket() const {
        const int W = 62;
        string border(W, '=');
        string sepline(W, '-');

        auto row = [&](const string& label, const string& value,
                       const string& vc = C::BWHITE) {
            int visLen = 2 + (int)label.size() + 2 + (int)value.size();
            int pad    = (W - visLen) > 0 ? (W - visLen) : 0;
            cout << C::BYELLOW << "  |" << C::RESET
                 << "  " << C::DIM << C::WHITE << left << setw(16) << label << C::RESET
                 << ": " << vc << value << C::RESET << string(pad, ' ')
                 << C::BYELLOW << "|\n" << C::RESET;
        };

        cout << "\n" << C::BYELLOW << "  +" << border << "+\n" << C::RESET;
        cout << C::BYELLOW << "  |" << C::RESET << C::BOLD << C::BG_BLACK
             << centerText("[*] YATRAEXPRESS BOOKING RECEIPT [*]", W)
             << C::RESET << C::BYELLOW << "|\n" << C::RESET;
        cout << C::BYELLOW << "  +" << sepline << "+\n" << C::RESET;

        row("Ticket ID",  ticketID,                           C::BCYAN);
        row("Passenger",  passengerName,                      C::BWHITE);
        row("Phone",      passengerPhone,                     C::BWHITE);
        row("Route",      routeID,                            C::BYELLOW);
        row("From",       fromCity,                           C::BGREEN);
        row("To",         toCity,                             C::BGREEN);
        row("Departure",  departure,                          C::CYAN);
        row("Bus Type",   busType,                            C::MAGENTA);

        string seatStr;
        for (size_t i = 0; i < seatNumbers.size(); i++) {
            seatStr += to_string(seatNumbers[i]);
            if (i + 1 < seatNumbers.size()) seatStr += ", ";
        }
        row("Seat(s)",    seatStr,                            C::BMAGENTA);
        row("Total Fare", "Rs. " + to_string((int)totalFare), C::BYELLOW);
        row("Booked On",  bookingTime,                        C::DIM);
        row("Status",
            cancelled ? "CANCELLED" : "CONFIRMED",
            cancelled ? C::BRED : C::BGREEN);

        cout << C::BYELLOW << "  +" << border << "+\n\n" << C::RESET;
    }
};

// ════════════════════════════════════════════════════
//  CLASS: ReservationSystem
// ════════════════════════════════════════════════════
class ReservationSystem {
private:
    map<string, Route>  routes;
    map<string, Ticket> tickets;

    void loadRoutes() {
        routes["R01"] = Route("R01","Mumbai",    "Pune",      350,  30,"06:00 AM","Volvo AC");
        routes["R02"] = Route("R02","Delhi",     "Agra",      280,  40,"07:30 AM","Semi-Sleeper");
        routes["R03"] = Route("R03","Bangalore", "Chennai",   780,  36,"09:00 PM","Sleeper AC");
        routes["R04"] = Route("R04","Hyderabad", "Goa",      1200,  32,"08:00 PM","Volvo AC");
        routes["R05"] = Route("R05","Jaipur",    "Jodhpur",   320,  44,"10:00 AM","Express");
        routes["R06"] = Route("R06","Chennai",   "Madurai",   450,  40,"11:00 PM","Sleeper");
        routes["R07"] = Route("R07","Kolkata",   "Digha",     280,  50,"06:30 AM","Express");
        routes["R08"] = Route("R08","Ahmedabad", "Surat",     220,  36,"08:00 AM","Volvo AC");
    }

    // ── File: Save all tickets to tickets.txt ─────────────────────
    void saveTicketsToFile() {
        ofstream file("tickets.txt");
        if (!file) {
            cout << C::BRED << "  [!] Warning: Could not save tickets.txt\n" << C::RESET;
            return;
        }
        for (auto it = tickets.begin(); it != tickets.end(); ++it) {
            const Ticket& t = it->second;
            // Format per line:
            // ticketID|passengerName|passengerPhone|routeID|fromCity|toCity|
            // busType|departure|bookingTime|totalFare|cancelled|seat1,seat2,...
            file << t.getID()          << "|"
                 << t.getName()        << "|"
                 << t.getPhone()       << "|"
                 << t.getRouteID()     << "|"
                 << t.getFromCity()    << "|"
                 << t.getToCity()      << "|"
                 << t.getBusType()     << "|"
                 << t.getDeparture()   << "|"
                 << t.getBookingTime() << "|"
                 << (int)t.getFare()   << "|"
                 << (t.isCancelled() ? "1" : "0") << "|";
            vector<int> seats = t.getSeats();
            for (size_t i = 0; i < seats.size(); i++) {
                file << seats[i];
                if (i + 1 < seats.size()) file << ",";
            }
            file << "\n";
        }
        file.close();
    }

    // ── File: Load tickets from tickets.txt on startup ─────────────
    void loadTicketsFromFile() {
        ifstream file("tickets.txt");
        if (!file) return;   // No file yet — first run, silently skip

        string line;
        while (getline(file, line)) {
            if (line.empty()) continue;

            // Split by '|'
            vector<string> fields;
            stringstream ss(line);
            string token;
            while (getline(ss, token, '|')) fields.push_back(token);

            // Expect exactly 12 fields
            if (fields.size() != 12) continue;

            string tid        = fields[0];
            string pName      = fields[1];
            string pPhone     = fields[2];
            string rID        = fields[3];
            string fromCity   = fields[4];
            string toCity     = fields[5];
            string busType    = fields[6];
            string departure  = fields[7];
            string bkTime     = fields[8];
            double fare       = stod(fields[9]);
            bool   isCancelled= (fields[10] == "1");

            // Parse comma-separated seat numbers
            vector<int> seats;
            stringstream ss2(fields[11]);
            string seatToken;
            while (getline(ss2, seatToken, ',')) {
                if (!seatToken.empty()) seats.push_back(stoi(seatToken));
            }

            // Rebuild ticket with saved bookingTime
            Ticket t(tid, pName, pPhone, rID, fromCity, toCity,
                     seats, fare, busType, departure, bkTime);
            if (isCancelled) t.cancel();
            tickets[tid] = t;

            // Re-book seats on the route if ticket is active
            if (!isCancelled && routes.find(rID) != routes.end()) {
                for (int s : seats) routes[rID].bookSeat(s);
            }
        }
        file.close();
    }

public:
    ReservationSystem() { enableColors(); loadRoutes(); loadTicketsFromFile(); }

    // ── 1. Display Routes ─────────────────────────────────────────
    void displayRoutes() {
        printHeader();
        drawBox("  AVAILABLE ROUTES  ", 70);
        cout << "\n  " << C::BG_MAGENTA << C::BOLD << C::WHITE
             << left << setw(6)<<" ID" << setw(13)<<" FROM" << setw(13)<<" TO"
             << setw(10)<<" FARE(Rs)" << setw(9)<<" TOTAL" << setw(8)<<" AVAIL"
             << setw(12)<<" DEPARTS" << " TYPE" << C::RESET << "\n";
        drawThinLine(88);
        for (auto it = routes.begin(); it != routes.end(); ++it) {
            const Route& r = it->second;
            int av = r.getAvailableSeats();
            string ac = av > 10 ? C::BGREEN : (av > 0 ? C::BYELLOW : C::BRED);
            cout << "  "
                 << C::BCYAN    << setw(6)  << left << r.getID()
                 << C::BWHITE   << setw(13) << r.getFrom()
                 << C::BYELLOW  << setw(13) << r.getTo()
                 << C::BGREEN   << setw(10) << (int)r.getFare()
                 << C::DIM      << setw(9)  << r.getCapacity()
                 << ac          << setw(8)  << av
                 << C::CYAN     << setw(12) << r.getDeparture()
                 << C::MAGENTA  << r.getBusType()
                 << C::RESET    << "\n";
        }
        drawThinLine(88);
        cout << "\n  " << C::DIM << "Total routes: " << routes.size() << C::RESET << "\n";
        pause();
    }

    // ── 2. Book Ticket ────────────────────────────────────────────
    void bookTicket() {
        printHeader();
        drawBox("  BOOK A TICKET  ", 70);
        cout << "\n";

        // Show route summary
        for (auto it = routes.begin(); it != routes.end(); ++it) {
            const Route& r = it->second;
            int av = r.getAvailableSeats();
            string ac = av > 10 ? C::BGREEN : (av > 0 ? C::BYELLOW : C::BRED);
            cout << "  " << C::BCYAN << r.getID() << C::RESET << "  "
                 << C::BWHITE << left << setw(12) << r.getFrom() << C::RESET << " --> "
                 << C::BYELLOW << setw(12) << r.getTo() << C::RESET
                 << "  Rs." << C::BGREEN << (int)r.getFare() << C::RESET
                 << "  " << C::DIM << r.getDeparture() << C::RESET
                 << "  [" << r.getBusType() << "]"
                 << "  Avail: " << ac << av << C::RESET << "\n";
        }
        cout << "\n";
        string rid;
        cout << C::BYELLOW << "  Enter Route ID (e.g. R01): " << C::RESET;
        cin >> rid;
        transform(rid.begin(), rid.end(), rid.begin(), ::toupper);

        if (routes.find(rid) == routes.end()) {
            cout << "\n  " << C::BRED << "[X] Route not found!\n" << C::RESET;
            pause(); return;
        }
        Route& rt = routes[rid];
        if (rt.getAvailableSeats() == 0) {
            cout << "\n  " << C::BRED << "[X] No seats available on this route!\n" << C::RESET;
            pause(); return;
        }

        rt.displaySeatMap();

        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        string name, phone;

        cout << C::BYELLOW << "  Passenger Name  : " << C::RESET;
        getline(cin, name);
        if (name.empty()) {
            cout << "\n  " << C::BRED << "[X] Name cannot be empty!\n" << C::RESET;
            pause(); return;
        }

        cout << C::BYELLOW << "  Phone Number    : " << C::RESET;
        getline(cin, phone);

        int num;
        cout << C::BYELLOW << "  Number of Seats : " << C::RESET;
        cin >> num;
        if (cin.fail() || num < 1 || num > rt.getAvailableSeats()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "\n  " << C::BRED << "[X] Invalid seat count (1-"
                 << rt.getAvailableSeats() << ")!\n" << C::RESET;
            pause(); return;
        }

        vector<int> chosen;
        for (int i = 0; i < num; i++) {
            int s;
            cout << C::BYELLOW << "  Seat #" << (i + 1) << "         : " << C::RESET;
            cin >> s;

            if (cin.fail() || s < 1 || s > rt.getCapacity()) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cout << "\n  " << C::BRED << "[X] Seat " << s
                     << " out of range (1-" << rt.getCapacity() << ")!\n" << C::RESET;
                pause(); return;
            }
            if (!rt.isSeatAvailable(s)) {
                cout << "\n  " << C::BRED << "[X] Seat " << s << " is already booked!\n" << C::RESET;
                pause(); return;
            }
            if (find(chosen.begin(), chosen.end(), s) != chosen.end()) {
                cout << "\n  " << C::BRED << "[X] Seat " << s << " selected twice!\n" << C::RESET;
                pause(); return;
            }
            chosen.push_back(s);
        }

        // Confirmation summary
        double totalFare = num * rt.getFare();
        cout << "\n";
        drawThinLine(56, C::CYAN);
        cout << "  Route    : " << C::BYELLOW << rt.getFrom() << " --> " << rt.getTo() << C::RESET << "\n"
             << "  Bus Type : " << C::MAGENTA << rt.getBusType()   << C::RESET << "\n"
             << "  Departs  : " << C::CYAN    << rt.getDeparture() << C::RESET << "\n"
             << "  Seats    : " << C::BMAGENTA;
        for (int s : chosen) cout << s << " ";
        cout << C::RESET << "\n"
             << "  Total    : " << C::BGREEN << "Rs. " << (int)totalFare << C::RESET << "\n";
        drawThinLine(56, C::CYAN);

        cout << "\n  " << C::BYELLOW << "Confirm booking? (y/n): " << C::RESET;
        char c; cin >> c;
        if (c == 'y' || c == 'Y') {
            for (int s : chosen) rt.bookSeat(s);
            string tid = generateTicketID();
            tickets[tid] = Ticket(tid, name, phone, rid,
                                   rt.getFrom(), rt.getTo(), chosen, totalFare,
                                   rt.getBusType(), rt.getDeparture());
            cout << "\n  " << C::BGREEN << "[+] Booking Confirmed!\n" << C::RESET;
            tickets[tid].printTicket();
            saveTicketsToFile();
        } else {
            cout << "\n  " << C::DIM << "Booking cancelled by user.\n" << C::RESET;
        }
        pause();
    }

    // ── 3. Cancel Ticket ──────────────────────────────────────────
    void cancelTicket() {
        printHeader();
        drawBox("  CANCEL TICKET  ", 70);
        cout << "\n";

        string tid;
        cout << C::BYELLOW << "  Enter Ticket ID (e.g. YX-0408-1001): " << C::RESET;
        cin >> tid;
        transform(tid.begin(), tid.end(), tid.begin(), ::toupper);

        if (tickets.find(tid) == tickets.end()) {
            cout << "\n  " << C::BRED << "[X] Ticket ID not found!\n" << C::RESET;
            pause(); return;
        }
        Ticket& t = tickets[tid];
        if (t.isCancelled()) {
            cout << "\n  " << C::BRED << "[X] Ticket is already cancelled!\n" << C::RESET;
            pause(); return;
        }

        t.printTicket();
        cout << "  " << C::BYELLOW << "Proceed with cancellation? (y/n): " << C::RESET;
        char c; cin >> c;
        if (c == 'y' || c == 'Y') {
            for (int s : t.getSeats())
                routes[t.getRouteID()].releaseSeat(s);
            t.cancel();
            cout << "\n  " << C::BGREEN << "[+] Ticket cancelled! Refund: Rs."
                 << (int)t.getFare() << C::RESET << "\n";
            cout << "  " << C::DIM << "Released seats: ";
            for (int s : t.getSeats()) cout << s << " ";
            cout << C::RESET << "\n";
            saveTicketsToFile();
        } else {
            cout << "\n  " << C::DIM << "Cancellation aborted.\n" << C::RESET;
        }
        pause();
    }

    // ── 4. Search Ticket ──────────────────────────────────────────
    void searchTicket() {
        printHeader();
        drawBox("  SEARCH TICKET  ", 70);
        cout << "\n";

        string tid;
        cout << C::BYELLOW << "  Enter Ticket ID: " << C::RESET;
        cin >> tid;
        transform(tid.begin(), tid.end(), tid.begin(), ::toupper);

        if (tickets.find(tid) != tickets.end())
            tickets[tid].printTicket();
        else
            cout << "\n  " << C::BRED << "[X] Ticket not found!\n" << C::RESET;
        pause();
    }

    // ── 5. Seat Map Viewer ────────────────────────────────────────
    void viewSeatMap() {
        printHeader();
        drawBox("  SEAT MAP VIEWER  ", 70);
        cout << "\n";

        for (auto it = routes.begin(); it != routes.end(); ++it) {
            const Route& r = it->second;
            cout << "  " << C::BCYAN << r.getID() << C::RESET
                 << "  " << r.getFrom() << " --> " << r.getTo() << "\n";
        }

        string rid;
        cout << "\n" << C::BYELLOW << "  Enter Route ID: " << C::RESET;
        cin >> rid;
        transform(rid.begin(), rid.end(), rid.begin(), ::toupper);

        if (routes.find(rid) != routes.end())
            routes[rid].displaySeatMap();
        else
            cout << "\n  " << C::BRED << "[X] Route not found!\n" << C::RESET;
        pause();
    }

    // ── 6. All Tickets ────────────────────────────────────────────
    void viewAllTickets() {
        printHeader();
        drawBox("  ALL TICKETS  ", 70);
        cout << "\n";

        if (tickets.empty()) {
            cout << "  " << C::DIM << "No tickets booked yet.\n" << C::RESET;
            pause(); return;
        }

        cout << "  " << C::BG_BLUE << C::BOLD << C::WHITE
             << left << setw(18)<<" TICKET ID" << setw(20)<<" PASSENGER"
             << setw(8)<<" ROUTE"  << setw(26)<<" JOURNEY"
             << setw(10)<<" FARE"  << " STATUS"
             << C::RESET << "\n";
        drawThinLine(96);

        int total = 0;
        for (auto it = tickets.begin(); it != tickets.end(); ++it) {
            it->second.printCompact();
            total++;
        }
        drawThinLine(96);
        cout << "  " << C::DIM << "Total tickets: " << total << C::RESET << "\n";
        pause();
    }

    // ── 7. Revenue Report ─────────────────────────────────────────
    void revenueReport() {
        printHeader();
        drawBox("  REVENUE & ANALYTICS REPORT  ", 70);
        cout << "\n";

        double grandTotal    = 0;
        int    grandBookings = 0;
        string mostPopular;
        int    maxBookings   = 0;

        cout << "  " << C::BG_MAGENTA << C::BOLD << C::WHITE
             << left << setw(6)<<" ROUTE" << setw(13)<<" FROM" << setw(13)<<" TO"
             << setw(10)<<" BOOKINGS" << setw(10)<<" CAPACITY"
             << setw(8)<<" AVAIL" << setw(12)<<" OCCUPANCY" << " REVENUE"
             << C::RESET << "\n";
        drawThinLine(90);

        for (auto it = routes.begin(); it != routes.end(); ++it) {
            const Route& r  = it->second;
            int    bk   = r.getTotalBookings();
            double rev  = r.getTotalRevenue();
            int    av   = r.getAvailableSeats();
            int    cap  = r.getCapacity();
            int    occ  = cap > 0 ? (int)((double)(cap - av) / cap * 100) : 0;

            grandTotal    += rev;
            grandBookings += bk;
            if (bk > maxBookings) { maxBookings = bk; mostPopular = it->first; }

            string ac = (av == 0)  ? C::BRED   : (av < 5   ? C::BYELLOW : C::BGREEN);
            string oc = (occ > 80) ? C::BRED   : (occ > 50 ? C::BYELLOW : C::BGREEN);

            cout << "  "
                 << C::BCYAN    << setw(6)  << left << r.getID()
                 << C::BWHITE   << setw(13) << r.getFrom()
                 << C::BYELLOW  << setw(13) << r.getTo()
                 << C::BMAGENTA << setw(10) << bk
                 << C::DIM      << setw(10) << cap
                 << ac          << setw(8)  << av
                 << oc          << setw(10) << (to_string(occ) + "%")
                 << C::BGREEN   << "Rs." << (int)rev
                 << C::RESET    << "\n";
        }

        drawThickLine(90, C::CYAN);
        cout << "  " << C::BOLD << C::BWHITE
             << left << setw(42) << "  GRAND TOTAL"
             << C::BMAGENTA << setw(10) << grandBookings
             << C::RESET << "                     "
             << C::BGREEN << C::BOLD << "Rs." << (int)grandTotal
             << C::RESET << "\n\n";

        if (!mostPopular.empty() && maxBookings > 0) {
            Route& mp = routes[mostPopular];
            cout << "  " << C::BG_YELLOW << C::BLK << C::BOLD
                 << "  [TROPHY] MOST POPULAR: " << mp.getID()
                 << "  " << mp.getFrom() << " --> " << mp.getTo()
                 << "  |  " << maxBookings << " booking(s)  "
                 << C::RESET << "\n\n";
        } else {
            cout << "  " << C::DIM << "No bookings recorded yet.\n" << C::RESET;
        }
        pause();
    }

    // ── Main Menu ─────────────────────────────────────────────────
    void run() {
        while (true) {
            printHeader();

            // Live stats
            int activeTix = 0, usedSeats = 0, totalSeats = 0;
            for (auto it = routes.begin(); it != routes.end(); ++it) {
                totalSeats += it->second.getCapacity();
                usedSeats  += (it->second.getCapacity() - it->second.getAvailableSeats());
            }
            for (auto it = tickets.begin(); it != tickets.end(); ++it)
                if (!it->second.isCancelled()) activeTix++;

            cout << "  " << C::DIM
                 << "Routes: "          << C::BWHITE  << routes.size()  << C::DIM
                 << "   Active Tickets: " << C::BWHITE  << activeTix       << C::DIM
                 << "   Occupied Seats: " << C::BYELLOW << usedSeats << "/" << totalSeats
                 << C::RESET << "\n\n";

            // Menu
            cout << "  " << C::BMAGENTA
                 << "+===============================+\n"
                 << "  |" << C::BYELLOW << C::BOLD
                 << centerText("  M A I N   M E N U  ", 31)
                 << C::BMAGENTA << "|\n"
                 << "  +===============================+\n" << C::RESET;

            auto item = [](const string& n, const string& l) {
                cout << "  " << C::BMAGENTA << "|" << C::RESET
                     << "  " << C::BGREEN << C::BOLD << "[" << n << "]" << C::RESET
                     << "  " << C::BWHITE << left << setw(22) << l << C::RESET
                     << C::BMAGENTA << "|\n" << C::RESET;
            };

            item("1", "View All Routes");
            item("2", "Book a Ticket");
            item("3", "Cancel Ticket");
            item("4", "Search Ticket");
            item("5", "View Seat Map");
            item("6", "All Tickets");
            item("7", "Revenue Report");
            item("0", "Exit");

            cout << "  " << C::BMAGENTA << "+===============================+\n" << C::RESET;
            cout << "\n  " << C::BYELLOW << "Your choice (0-7): " << C::RESET;

            int ch;
            if (!(cin >> ch)) {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }

            switch (ch) {
                case 1: displayRoutes();  break;
                case 2: bookTicket();     break;
                case 3: cancelTicket();   break;
                case 4: searchTicket();   break;
                case 5: viewSeatMap();    break;
                case 6: viewAllTickets(); break;
                case 7: revenueReport();  break;
                case 0:
                    clearScreen();
                    cout << "\n\n  " << C::BYELLOW << C::BOLD
                         << "  [*]  Thank you for using YatraExpress!\n"
                         << "        Safe travels across India!\n\n"
                         << C::RESET;
                    return;
                default:
                    cout << "\n  " << C::BRED << "[X] Invalid option! Enter 0-7.\n" << C::RESET;
                    pause();
            }
        }
    }
};

int main() {
    ReservationSystem sys;
    sys.run();
    return 0;
}