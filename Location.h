#ifndef LOCATION_H
#define LOCATION_H

#include <string>
#include <vector>

using namespace std;

class Location {
public:
    int id;
    string name;
    string description;

    vector<string> choices;
    vector<int> destinations;
};

#endif