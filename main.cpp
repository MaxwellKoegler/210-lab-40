//Maxwell Koegler | COMSC 210 | Lab 40

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
using namespace std;

struct Stop {
    string id;
    string nm;
    int rt;
    int wt;
    bool xf;
};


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
    cout << s.id << " - " << s.nm << " | Route " << s.rt << " | Wait " << s.wt << " min | Transfer: ";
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
        cout << "Stop not found." << endl;
    }
}

void all(unordered_map<string, Stop>& mp) {
}