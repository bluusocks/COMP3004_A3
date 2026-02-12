#ifndef ELEVATOR_H
#define ELEVATOR_H

#include <deque>
#include "door.h"


class Elevator
{
private:
    int num; //elevator number
    int currentFloor;
    bool overload;
    std::deque<int> destination; //deque, keeps track of the elevator's current and future destinations
    Door* door;
public:
    //con/de structor
    Elevator(int);
    Elevator(const Elevator&);

    //getters
    int getNum();
    int getCurrentFloor();
    int getDestination();
    int getNumDestinations();
    bool isOverloaded();
    Door* getDoor();

    //setters
    void setCurrentFloor(int);
    void setOverload(bool);

    //functionality
    void addDestination(int);
    void addNextDestination(int);
    void clearDestination();
    void arrived();
};

#endif // ELEVATOR_H
