#include <cstdlib>
#include <iostream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct Patient {
    int id;
    string name;
    int severity;  
};

struct Compare {
    bool operator()(const Patient& a, const Patient& b) const {
        if (a.severity != b.severity) return a.severity > b.severity;
        return a.id > b.id;
    }
};

const string levels[6] = {"", "Resuscitation", "Emergent", "Urgent", "Less urgent", "Non-urgent"};

int readInt(const string& msg, int lo, int hi) {
    int x;
    while (true) {
        cout << msg;
        if (cin >> x) {
            cin.ignore(10000, '\n');            
            if (x >= lo && x <= hi) return x;
        } else {
            if (cin.eof()) exit(0);            
            cin.clear();                        
            cin.ignore(10000, '\n');            
        }
        cout << "Invalid input, enter a number from " << lo << " to " << hi << "\n";
    }
}

int main() {
    priority_queue<Patient, vector<Patient>, Compare> waiting;
    int nextId = 1;
    int choice;

    do {
        cout << "\n1) Register patient\n2) Call next patient\n3) Show waiting list\n0) Exit\n";
        choice = readInt("Choice: ", 0, 3);

        if (choice == 1) {
            Patient p;
            p.id = nextId++;
            cout << "Name: ";
            if (!getline(cin, p.name)) break;
            cout << "Severity: ";
            for (int s = 1; s <= 5; ++s) cout << s << "=" << levels[s] << " ";
            cout << "\n";
            p.severity = readInt("Severity (1-5): ", 1, 5);
            waiting.push(p);
            cout << "Registered #" << p.id << " " << p.name << "\n";
        }
        else if (choice == 2) {
            if (waiting.empty()) {
                cout << "No patients waiting.\n";
            } else {
                Patient p = waiting.top();     
                waiting.pop();                
                cout << "Next: #" << p.id << " " << p.name
                     << " (" << levels[p.severity] << ")\n";
            }
        }
        else if (choice == 3) {
            if (waiting.empty()) {
                cout << "Waiting room is empty.\n";
            } else {
                auto copy = waiting;            
                int rank = 1;
                while (!copy.empty()) {
                    Patient p = copy.top();
                    cout << rank++ << ". #" << p.id << " " << p.name
                         << " - " << levels[p.severity] << "\n";
                    copy.pop();
                }
            }
        }
    } while (choice != 0);

    cout << "Goodbye. " << waiting.size() << " patient(s) still waiting.\n";
    return 0;
}
