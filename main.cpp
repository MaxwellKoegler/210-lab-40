//Maxwell Koegler | COMSC 210 | Lab 41

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>
using namespace std;

struct Stop { //struct holding all the stop information
    string id;
    string nm;
    int rt;
    int wt;
    bool xf;
};

void load(unordered_map<string, Stop>& mp, string fn); //func protos
void show(Stop s);
void look(unordered_map<string, Stop>& mp);
void all(unordered_map<string, Stop>& mp);


int main() {
    unordered_map<string, Stop> mp; //unordered map
    load(mp, "stops.txt");
    cout << "Loaded " << mp.size() << " stops." << endl;

    int c = -1;
    while (c != 0) {
        cout << "\n<<== Transit Route Planner ==>>" << endl; //menue
        cout << "------------------------------" << endl;
        cout << "1. Look up stop by ID" << endl;
        cout << "2. List all stops" << endl;
        cout << "3. Find fastest route" << endl;
        cout << "4. Add rider to a stop" << endl;
        cout << "5. Bus arrives (board riders)" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";

        cin >> c;

        if (c == 1) { //menue slection scheme
            look(mp);
        } else if (c == 2) {
            all(mp);
        } else if (c >= 3 && c <= 5) {
            cout << "Coming soon" << endl;
        }
    }
    cout << "Goodbye!" << endl;
    return 0;

}

void load(unordered_map<string, Stop>& mp, string fn) {
    ifstream fin(fn);
    Stop s;
    while (fin >> s.id >> s.rt >> s.wt >> s.xf) {
        getline(fin, s.nm);
        s.nm = s.nm.substr(1);
        mp[s.id] = s;
    }
    fin.close();
}

void show(Stop s) {
    cout << s.id << " - " << s.nm << " | Route " << s.rt << " | Wait " << s.wt << " min | Transfer: "; // stop tables
    if (s.xf) {
        cout << "Yes";
    } else {
        cout << "No";
    }
    cout << endl;
}

void look(unordered_map<string, Stop>& mp) {
    string id;
    cout << "Enter stop ID: ";
    cin >> id;
    if (mp.count(id)) {
        show(mp[id]);
    } else {
        cout << "Stop not found." << endl; //stop search fallback
    }
}


void all(unordered_map<string, Stop>& mp) {
    for (auto& p : mp) {
        show(p.second);
    }
}