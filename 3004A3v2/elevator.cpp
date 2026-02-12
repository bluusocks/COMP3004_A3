#include "elevator.h"

Elevator::Elevator(int n)
{
    num = n;
    currentFloor = 0;
    overload = false;
    door = new Door();
}

Elevator::Elevator(const Elevator& elev)
{
    //copy constructor, needed since putting the elevators in a destructor was getting rid of variables
    this->num = elev.num;
    this->currentFloor = elev.currentFloor;
    this->overload = elev.overload;
    this->destination = elev.destination;
    this->door = elev.door;
}

int Elevator::getNum() { return num; }

int Elevator::getCurrentFloor() { return currentFloor; }

int Elevator::getDestination() {
    if(destination.empty()){
        return -1;
    }
    return destination.front();
}

int Elevator::getNumDestinations() { return destination.size(); }

void Elevator::clearDestination() {
    while(!destination.empty())
        destination.pop_front();
}

bool Elevator::isOverloaded() { return overload; }

Door* Elevator::getDoor() { return door; }

void Elevator::setCurrentFloor(int fl) { currentFloor = fl; }

void Elevator::addDestination(int fl) { destination.push_front(fl); }

void Elevator::addNextDestination(int fl) { destination.push_back(fl); }

void Elevator::arrived() { destination.pop_front(); }

void Elevator::setOverload(bool yn) { overload = yn; }
