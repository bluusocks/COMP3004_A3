#ifndef CONTROLSYSTEM_H
#define CONTROLSYSTEM_H

#include "elevator.h"
#include "floor.h"
#include <vector>
#include <string>

using namespace std;

class ControlSystem
{
private:
    vector<Elevator> elevators;
    vector<Floor> floors;
    int numElevators;
    int numFloors;
    bool isFire;
    bool isPower;
public:
    //con/de structors
    ControlSystem(int, int);
    ControlSystem();
    ~ControlSystem();

    //getters
    int getNumElevators();
    int getNumFloors();

    //functionality
    string goUp(int, int);
    string goDown(int, int);
    string goDest(int, int, int);
    void toggleOverload(int);
    void fire();
    void powerOut();
    string help(int);
    string doorBlock(int);

    //the passage of time
    string stepTime();
};

#endif // CONTROLSYSTEM_H
