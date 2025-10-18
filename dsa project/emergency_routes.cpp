#include "emergency_routes.h"
#include <queue>

EmergencyRoutes::EmergencyRoutes(int vertices) {
    // Initialize if necessary, like setting up adjList size (or anything related to vertices)
}

void EmergencyRoutes::addRoute(std::string from, std::string to, int distance) {
    adjList[from].push_back({to, distance});
    adjList[to].push_back({from, distance});
}

void EmergencyRoutes::displayRoutes() {
    std::cout << "Displaying routes..." << std::endl;
    for (const auto& route : adjList) {
        std::cout << route.first << " -> ";
        for (const auto& connection : route.second) {
            std::cout << connection.first << " (" << connection.second << " km) ";
        }
        std::cout << std::endl;
    }
}
