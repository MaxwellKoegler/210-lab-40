//Maxwell Koegler | COMSC 210 | Lab 42

#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>
#include <queue>

const int CAP = 3;
using namespace std;

struct Stop { //struct holding all the stop information
    string id;
    string nm;
    int rt;
    int wt;
    bool xf;
};

void load(unordered_map<string, Stop>& mp, string fn); //func protos
void edges(unordered_map<string, vector<pair<string, int>>>& g, string fn);
void show(Stop s);
void look(unordered_map<string, Stop>& mp);
void all(unordered_map<string, Stop>& mp);
void conn(unordered_map<string, Stop>& mp, unordered_map<string, vector<pair<string, int>>>& g);
void route(unordered_map<string, Stop>& mp, unordered_map<string, vector<pair<string, int>>>& g);
void addr(unordered_map<string, Stop>& mp, unordered_map<string, queue<string>>& q);
void board(unordered_map<string, Stop>& mp, unordered_map<string, queue<string>>& q);

int main() {
    unordered_map<string, Stop> mp; //unordered map
    unordered_map<string, vector<pair<string, int>>> g; //adjacency graph
    unordered_map<string, queue<string>> q;
    load(mp, "stops.txt");
    edges(g, "edges.txt");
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
        cout << "6. Show stop connections" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";

        cin >> c;
        if (cin.fail()) { //fail
            cin.clear();
             cin.ignore(1000, '\n'); // to prevent spam
            cout << "Invalid choice. " << endl;
            c = -1;
        } else if (c == 1) { //menu selection scheme
            look(mp);
        } else if (c == 2) {
            all(mp);
        } else if (c == 3) {
            route(mp, g);
        } else if (c == 4) {
            addr(mp, q);
        } else if (c == 5) {
            board(mp, q);
        } else if (c == 6) {
            conn(mp, g);
        } else if (c != 0) {
            cout << "Invalid choice. " << endl;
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

void edges(unordered_map<string, vector<pair<string, int>>>& g, string fn) {
    ifstream fin(fn);
    string a, b;
    int t;
    while (fin >> a >> b >> t) { //double sided roads
        g[a].push_back({b, t});
        g[b].push_back({a, t});
    }
    fin.close();
}

void conn(unordered_map<string, Stop>& mp, unordered_map<string, vector<pair<string, int>>>& g) {
    string id;
    cout << "Enter stop ID: ";
    cin >> id;
    if (!mp.count(id)) {
        cout << "Stop not found. " << endl;
        return;
    }
    cout << mp[id].nm << " connects to: " << endl;
    for (auto& e : g[id]) {
        cout << "  " << e.first << " -  " << mp[e.first].nm << " (" << e.second << " min) " << endl;
    }
    
}

void route(unordered_map<string, Stop>& mp, unordered_map<string, vector<pair<string, int>>>& g) {
    string a, b;
    cout << "Start stop ID: ";
    cin >> a;
    cout << "End stop ID: ";
    cin >> b;
    if (!mp.count(a) || !mp.count(b)) {
        cout << "Stop not found. " << endl;
        return;
    }

    unordered_map<string, int> d; //best to each stop
    unordered_map<string, string> pv; //from
    for (auto& p : mp) {
        d[p.first] = 1000000;
    }
    // min heap for closest stop first
    priority_queue<pair<int, string>, vector<pair<int, string>>, greater<pair<int, string>>> pq;
    d[a] = 0;
    pq.push({0, a});

    while (!pq.empty()) {
        int t = pq.top().first;
        string u = pq.top().second;
        pq.pop();
        if (t > d[u]) { //old entry, already found faster
            continue;
        }
        for (auto& e : g[u]) {
            int nt = t + e.second;
            if (nt < d[e.first]) {
                d[e.first] = nt;
                pv[e.first] = u;
                pq.push({nt, e.first});
            }
        }
    }

    vector<string> ph; //built backwards from
    string s = b;
    while (s != a) {
        ph.push_back(s);
        s = pv[s];
    }

    ph.push_back(a);

    cout << "Fastest Route: " << d[b] << " min " << endl;
    for (int i = (int)ph.size() - 1; i >= 0; i--) {
        cout << "  " << ph[i] << " - " << mp[ph[i]].nm << endl;
    }

}

void addr(unordered_map<string, Stop>& mp, unordered_map<string, queue<string>>& q) {
    string id, r;
    cout << "Enter stop ID: ";
    cin >> id;
    if (!mp.count(id)) {
        cout << "Stop not found." << endl;
        return;
    }
    cout << "Rider name: ";
    cin >> r;
    q[id].push(r); //joins the back of the line
    cout << r << " is waiting at " << mp[id].nm << ". " << q[id].size() << " in line." << endl;
}

void board(unordered_map<string, Stop>& mp, unordered_map<string, queue<string>>& q) {
    string id;
    cout << "Enter stop ID: ";
    cin >> id;
    if (!mp.count(id)) {
        cout << "Stop not found." << endl;
        return;
    }
    if (q[id].empty()) {
        cout << "No riders waiting at " << mp[id].nm << "." << endl;
        return;
    }
    cout << "Bus arrives at " << mp[id].nm << " (room for " << CAP << ")" << endl;
    int n = 0;
    while (!q[id].empty() && n < CAP) { //first boards first
        cout << "  " << q[id].front() << " boards" << endl;
        q[id].pop();
        n++;
    }
    cout << q[id].size() << " still waiting." << endl;
}

