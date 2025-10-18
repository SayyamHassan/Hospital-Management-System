#ifndef EMERGENCY_ROUTES_H
#define EMERGENCY_ROUTES_H

#include <iostream>
#include <vector>
#include <unordered_map>
#include <limits>

class EmergencyRoutes {
private:
    std::unordered_map<std::string, std::vector<std::pair<std::string, int>>> adjList;

public:
    EmergencyRoutes();  // Default constructor
    EmergencyRoutes(int vertices);  // Constructor with parameter
    void addRoute(std::string from, std::string to, int distance);
    void findShortestRoute(std::string start, std::string end);
    void displayRoutes();  // Added method to display routes
};

#endif
