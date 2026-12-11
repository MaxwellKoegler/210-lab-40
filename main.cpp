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
        
    }