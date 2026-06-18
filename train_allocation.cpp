#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <vector>
#include <iomanip>
#include <sstream>
#include <algorithm>
using namespace std;

// ─── Enumerations ────────────────────────────────────────────────────────────

enum class TrainType { EXPRESS, PASSENGER, FREIGHT, LOCAL };
enum class PlatformStatus { FREE, OCCUPIED };

string trainTypeStr(TrainType t) {
    switch (t) {
        case TrainType::EXPRESS:   return "Express";
        case TrainType::PASSENGER: return "Passenger";
        case TrainType::FREIGHT:   return "Freight";
        case TrainType::LOCAL:     return "Local";
    }
    return "Unknown";
}

// ─── Structures ───────────────────────────────────────────────────────────────

struct Train {
    string trainId;
    string trainName;
    TrainType type;
    string source;
    string destination;
    string scheduledArrival;   // "HH:MM"
    string scheduledDeparture; // "HH:MM"
    int duration;           // minutes
    int priority;         

    Train() = default;
    Train(string id, string name, TrainType t, string src, string dst,
          string arrival, string departure, int dur)
        : trainId(id), trainName(name), type(t), source(src), destination(dst),
          scheduledArrival(arrival), scheduledDeparture(departure), duration(dur)
    {
        switch (t) {
            case TrainType::EXPRESS:   priority = 1; break;
            case TrainType::PASSENGER: priority = 2; break;
            case TrainType::LOCAL:     priority = 3; break;
            case TrainType::FREIGHT:   priority = 4; break;
        }
    }
};

struct Platform {
    int    platformNo;
    bool   isOccupied;
    Train  currentTrain;
    string occupiedFrom;
    string occupiedTill;
    vector<pair<Train, string>> history; 

    Platform() : platformNo(0), isOccupied(false) {}
    explicit Platform(int no) : platformNo(no), isOccupied(false) {}
};



struct TrainComparator {
    bool operator()(const Train& a, const Train& b) {
        return a.priority > b.priority; // min-heap on priority
    }
};



class TrainPlatformSystem {
private:
    int totalPlatforms;
    map<int, Platform>                             platforms;   // DS 1: Map
    priority_queue<Train, vector<Train>, TrainComparator> waitingQueue; // DS 2: Priority Queue (derived from queue)
    int allocatedCount;
    int waitlistedCount;

public:
    explicit TrainPlatformSystem(int n) : totalPlatforms(n), allocatedCount(0), waitlistedCount(0) {
        for (int i = 1; i <= n; i++)
            platforms[i] = Platform(i);
        cout << "[SYSTEM] Initialized with " << n << " platforms.\n";
    }

 
    int findFreePlatform() {
        for (auto& [no, plat] : platforms)
            if (!plat.isOccupied)
                return no;
        return -1; // all occupied
    }

   
    bool allocatePlatform(Train& train) {
        int platNo = findFreePlatform();
        if (platNo == -1) {
          
            waitingQueue.push(train);
            waitlistedCount++;
            cout << "[WAITLIST] Train " << train.trainId << " (" << train.trainName
                 << ") added to waiting queue. Queue size: " << waitingQueue.size() << "\n";
            return false;
        }

        Platform& plat = platforms[platNo];
        plat.isOccupied    = true;
        plat.currentTrain  = train;
        plat.occupiedFrom  = train.scheduledArrival;
        plat.occupiedTill  = train.scheduledDeparture;
        plat.history.push_back({train, train.scheduledArrival});
        allocatedCount++;

        cout << "[ALLOCATED] Train " << train.trainId << " (" << train.trainName
             << ") → Platform " << platNo
             << " | Arrival: " << train.scheduledArrival
             << " | Departure: " << train.scheduledDeparture << "\n";
        return true;
    }


    void freePlatform(int platNo) {
        if (platforms.find(platNo) == platforms.end()) {
            cout << "[ERROR] Platform " << platNo << " not found.\n";
            return;
        }
        Platform& plat = platforms[platNo];
        if (!plat.isOccupied) {
            cout << "[INFO] Platform " << platNo << " is already free.\n";
            return;
        }

        string departed = plat.currentTrain.trainId;
        plat.isOccupied = false;
        cout << "[DEPARTED] Train " << departed << " left Platform " << platNo << ".\n";

       
        if (!waitingQueue.empty()) {
            Train next = waitingQueue.top();
            waitingQueue.pop();
            waitlistedCount--;
            cout << "[QUEUE→PLATFORM] Assigning waiting train " << next.trainId << " to Platform " << platNo << ".\n";
            plat.isOccupied   = true;
            plat.currentTrain = next;
            plat.occupiedFrom = next.scheduledArrival;
            plat.occupiedTill = next.scheduledDeparture;
            plat.history.push_back({next, next.scheduledArrival});
            allocatedCount++;
        }
    }

   
    void displayStatus() const {
        cout << "\n╔══════════════════════════════════════════════════════════════╗\n";
        cout << "║            TRAIN PLATFORM STATUS BOARD                      ║\n";
        cout << "╠══════════════════════════════════════════════════════════════╣\n";
        cout << left
             << setw(10) << "Platform"
             << setw(12) << "Status"
             << setw(14) << "Train ID"
             << setw(22) << "Train Name"
             << setw(10) << "Arrival"
             << setw(12) << "Departure" << "\n";
        cout << string(80, '-') << "\n";

        for (const auto& [no, plat] : platforms) {
            cout << setw(10) << ("  P-" + to_string(no));
            if (plat.isOccupied) {
                cout << setw(12) << "OCCUPIED"
                     << setw(14) << plat.currentTrain.trainId
                     << setw(22) << plat.currentTrain.trainName
                     << setw(10) << plat.currentTrain.scheduledArrival
                     << setw(12) << plat.currentTrain.scheduledDeparture;
            } else {
                cout << setw(12) << "FREE"
                     << setw(14) << "---"
                     << setw(22) << "---"
                     << setw(10) << "---"
                     << setw(12) << "---";
            }
            cout << "\n";
        }

        cout << "╚══════════════════════════════════════════════════════════════╝\n";
        cout << "Waiting Queue Size: " << waitingQueue.size()
             << " | Total Allocated: " << allocatedCount
             << " | Total Waitlisted: " << waitlistedCount << "\n\n";
    }

 
    void displayHistory() const {
        cout << "\n=== PLATFORM ALLOCATION HISTORY ===\n";
        for (const auto& [no, plat] : platforms) {
            cout << "\nPlatform " << no << " handled " << plat.history.size() << " train(s):\n";
            for (const auto& [t, time] : plat.history)
                cout << "  → " << t.trainId << " (" << t.trainName << ") at " << time << "\n";
        }
    }


    void summary() const {
        int occupied = 0;
        for (const auto& [no, plat] : platforms)
            if (plat.isOccupied) occupied++;

        cout << "\n=== SYSTEM SUMMARY ===\n";
        cout << "Total Platforms  : " << totalPlatforms << "\n";
        cout << "Occupied Now     : " << occupied << "\n";
        cout << "Free Now         : " << (totalPlatforms - occupied) << "\n";
        cout << "Trains Allocated : " << allocatedCount << "\n";
        cout << "Trains Waitlisted: " << waitlistedCount << "\n";
        cout << "Waiting Queue    : " << waitingQueue.size() << "\n";
    }


    const map<int, Platform>& getPlatforms() const { return platforms; }
    int getWaitingCount() const { return waitingQueue.size(); }
};



int main() {
    cout << "====================================================\n";
    cout << "   TRAIN PLATFORM ALLOCATION SYSTEM - Demo Run\n";
    cout << "====================================================\n\n";

    TrainPlatformSystem system(4); // 4 platforms


    vector<Train> trains = {
        Train("TRN-101", "Rajdhani Express",   TrainType::EXPRESS,   "Delhi",   "Mumbai",   "06:00", "06:45", 45),
        Train("TRN-102", "Shatabdi Express",   TrainType::EXPRESS,   "Mumbai",  "Pune",     "07:10", "07:55", 45),
        Train("TRN-103", "Mumbai Mail",        TrainType::PASSENGER, "Kolkata", "Mumbai",   "08:30", "09:15", 45),
        Train("TRN-104", "Deccan Queen",       TrainType::PASSENGER, "Pune",    "Mumbai",   "09:00", "09:50", 50),
        Train("TRN-105", "Goods Express",      TrainType::FREIGHT,   "Chennai", "Delhi",    "09:30", "10:30", 60),
        Train("TRN-106", "City Local",         TrainType::LOCAL,     "Thane",   "CST",      "10:00", "10:25", 25),
    };

    cout << "\n--- Allocating Trains ---\n";
    for (auto& t : trains)
        system.allocatePlatform(t);

    system.displayStatus();

    cout << "\n--- Freeing Platform 1 ---\n";
    system.freePlatform(1);
    system.displayStatus();

    cout << "\n--- Freeing Platform 3 ---\n";
    system.freePlatform(3);
    system.displayStatus();

    system.displayHistory();
    system.summary();

    return 0;
}
