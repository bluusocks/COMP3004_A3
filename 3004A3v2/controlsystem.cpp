#include "controlsystem.h"
#include <iostream>
#include <sstream>
#include <QLibrary>

ControlSystem::ControlSystem(int numElv, int numFlr)
{
    numElevators = numElv;
    numFloors = numFlr;
    isFire = false;
    isPower = true;

    //GENERATES FLOORS
    for(int i=0; i<numFloors; i++){
        Floor *flr = new Floor(i);
        floors.push_back(*flr);
    }

    //GENERATES ELEVATORS
    for(int i=0; i<numElevators; i++){
        Elevator *elev = new Elevator(i);
        elevators.push_back(*elev);
    }
}

ControlSystem::ControlSystem()
{
    //default constructor
    numElevators = 0;
    numFloors = 0;
}

ControlSystem::~ControlSystem(){
    //destructor for the elevator and floor vectors
    elevators.clear();
    floors.clear();
}

int ControlSystem::getNumElevators(){ return numElevators; }

int ControlSystem::getNumFloors(){ return numFloors; }

//what to do when a passenger on a floor presses the 'up' button
string ControlSystem::goUp(int fl, int aStrat)
{
    bool allocated = false;
    int closestDest = 50000; //these are set to unrealistically large numbers so math works later without accidents
    int closest;
    int smallestQueueSize = 50000;
    int smallestQueue;
    stringstream ss;

    //what to do depends on the allocation strategy.
    switch(aStrat){
    //strategy 0 is a semi-efficient algorithm, meant to minimize the amount of movement the elevator should do
    case 0:
        //looks for idle, if an elevators destination is set to -1, it is idle
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() == -1){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //looks for any on the way (if the requested destination is between the elevator and the current destination)
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() > fl && fl > elevators[i].getCurrentFloor()){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //otherwise, looks for the elevator whose current destination is closest.
        for(int i=0; i<numElevators; i++){
            if(abs(elevators[i].getDestination() - fl) < closestDest) { //the previously mentioned math
                closest = elevators[i].getNum();
                closestDest = elevators[i].getDestination();
            }
        }
        elevators[closest].addDestination(fl);
        break;

    //strategy 1 is meant to balance the load between the elevators fairly,
        //it looks for idle elevators first, if there are none it sends the elevator with the smallest destination deque
    case 1:
        //looks for idle
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() == -1){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //otherwise adds to the back of the elevator with the least number of destinations
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getNumDestinations() < smallestQueueSize) {
                smallestQueueSize = elevators[i].getNumDestinations();
                smallestQueue = elevators[i].getNum();
            }
        }
        elevators[smallestQueue].addNextDestination(fl);
        break;
    default:
        return "Allocation Strategy Error";
    }

    ss << "Passenger on floor " << fl << " requests to go up " << endl;
    return ss.str();
}

//what to do when a passenger presses the 'down' button on a floor
string ControlSystem::goDown(int fl, int aStrat)
{
    bool allocated = false;
    int closestDest = 50000;
    int closest;
    int smallestQueueSize = 50000;
    int smallestQueue;
    stringstream ss;

    //what to do depends on allocation strategy, same as go up
    switch(aStrat){
    case 0:
        //looks for idle
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() == -1){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //looks for any on the way
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() < fl && fl < elevators[i].getCurrentFloor()){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //otherwise, looks for the elevator whose current destination is closest.
        for(int i=0; i<numElevators; i++){
            if(abs(elevators[i].getDestination() - fl) < closestDest) {
                closest = elevators[i].getNum();
                closestDest = elevators[i].getDestination();
            }
        }
        elevators[closest].addNextDestination(fl);
        break;


    case 1:
        //looks for idle
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getDestination() == -1){
                elevators[i].addDestination(fl);
                allocated = true;
                break;
            }
        }
        if(allocated == true) break;

        //otherwise adds to the back of the elevator with the least number of destinations
        for(int i=0; i<numElevators; i++){
            if(elevators[i].getNumDestinations() < smallestQueueSize) {
                smallestQueueSize = elevators[i].getNumDestinations();
                smallestQueue = elevators[i].getNum();
            }
        }
        elevators[smallestQueue].addNextDestination(fl);
        break;
    default:
        return "allocation strategy error";
    }

    ss << "Passenger on floor " << fl << " requests to go down " << endl;
    return ss.str();
}

string ControlSystem::goDest(int elv, int fl, int aStrat)
{
    stringstream ss;


    switch(aStrat){
    case 0:
        //if elevator is idle, send to floor
        if(elevators[elv].getDestination() == -1){
            elevators[elv].addDestination(fl);
            break;
        }

        //if requested floor is on the way to its current destination, add to the front of the queue
        //case: elevator currently going up
        if(elevators[elv].getCurrentFloor()<elevators[elv].getDestination()){
            if(fl < elevators[elv].getDestination() && fl > elevators[elv].getCurrentFloor()){
                elevators[elv].addDestination(fl);
                break;
            }
        }
        //case: elevator currently going down
        else if(elevators[elv].getCurrentFloor()>elevators[elv].getDestination()){
            if(fl > elevators[elv].getDestination() && fl < elevators[elv].getCurrentFloor()){
                elevators[elv].addDestination(fl);
                break;
            }
        }

        //otherwise adds to the back of the queue
        elevators[elv].addNextDestination(fl);
        break;


    case 1:
        //checks if idle
        if(elevators[elv].getDestination() == -1){
            elevators[elv].addDestination(fl);
            break;
        }

        //otherwise adds to the back of the destination deque
        elevators[elv].addNextDestination(fl);
        break;
    default:
        return "allocation strategy error";
    }

    ss << "Passenger in elevator " << elv << " requests to go to floor " << fl << endl;
    return ss.str();
}

void ControlSystem::toggleOverload(int elv)
{
    if(elevators[elv].isOverloaded()){
        elevators[elv].setOverload(false);
    }
    else
    {
        elevators[elv].setOverload(true);
    }

}

void ControlSystem::fire()
{
    if(isFire == false){
        isFire = true;
        //if theres a fire, all queues should be cleared and elevators should go straight to ground floor
        for(int i=0;i<numElevators;i++){
            elevators[i].clearDestination();
            elevators[i].addDestination(0);
        }
    }
    else if(isFire == true){
        isFire = false;
    }
}

void ControlSystem::powerOut()
{
    if(isPower == true){
        isPower = false;
        for(int i=0;i<numElevators;i++){
            //if there's a power outage, all destinations should be cleared and elevators go straight to ground floor
            elevators[i].clearDestination();
            elevators[i].addDestination(0);
        }
    }
    else if(isPower == false){
        isPower = true;
    }
}

string ControlSystem::help(int elv)
{
    //when the help button is pressed, simulate a help call
    stringstream ss;

    ss << "elevator " << elv << " is calling for help. 5. 4. 3. 2. 1. no response from building maintainance, contacting emergency services." << endl;
    return ss.str();
}

string ControlSystem::doorBlock(int elv)
{
    stringstream ss;

    if(elevators[elv].getDoor()->isObstructed()){
        ss << "The door on elevator " << elv << " is no longer obstructed." << endl;
        elevators[elv].getDoor()->setObstructed(false);
    }
    else
    {
        ss << "The door on elevator " << elv << " has been obstructed." << endl;
        elevators[elv].getDoor()->setObstructed(true);
    }

    return ss.str();
}

string ControlSystem::stepTime()
{
    //this simulates the passage of time, since I didn't have time to set up threads to do this for each elevator

    stringstream ss;

    //FIRE CHECK
    if(isFire){
        ss << "Fire! sending all elevators to the ground floor. " << endl;
    }

    //POWER CHECK
    if(!isPower){
        ss << "Power outage! sending all elevators to the ground floor. " << endl;
    }

    //manage traversal of each elevator
    for(int i=0;i<numElevators;i++){
        int cfloor = elevators[i].getCurrentFloor();
        int dfloor = elevators[i].getDestination();

        //OVERLOAD CHECK
        if(elevators[i].isOverloaded()){
            ss << "elevator " << i << " is overloaded! Waiting to correct load" << endl;
            continue;
        }

        //ELEVATOR FLOOR TRAVERSAL

        //IF ARRIVES AT FLOOR
        if(cfloor==dfloor){
            //when the elevator arrives and the doors are not open, we want to open them
            if(!elevators[i].getDoor()->isOpen()){
                ss << "elevator " << i << " has arrived at floor " << dfloor << ", doors open" << endl;
                elevators[i].getDoor()->openDoor();
                continue;
            }
            //after, if the elevator has arrived and the doors are open, we want to try to close them
            else{
                //IF THE DOORS ARE OBSTRUCTED
                if(elevators[i].getDoor()->isObstructed()){
                    elevators[i].getDoor()->incObstructionCount(); //increment the obstruction count so we know when we should send an alert
                    if(elevators[i].getDoor()->getObstructionCount()>=3){
                        ss << "The doors are obstructed, preventing them from closing" << endl;
                    }
                    ss << "elevator " << i << " has arrived at floor " << dfloor << ", doors open" << endl;
                    continue;
                }
                //OTHERWISE
                ss << "elevator " << i << " doors closed" << endl;
                elevators[i].getDoor()->closeDoor();
                elevators[i].arrived();
                dfloor = -1;
                continue;
            }
        }
        //THE ELEVATOR IS IDLE
        if(dfloor==-1){
            ss << "elevator " << i << " is at floor " << elevators[i].getCurrentFloor() << " and is idle" << endl;
            continue;
        }
        //THE ELEVATOR IS MOVING
        else if(cfloor!=dfloor){
            if(cfloor<dfloor) elevators[i].setCurrentFloor(++cfloor);
            if(cfloor>dfloor) elevators[i].setCurrentFloor(--cfloor);
        }
        ss << "elevator " << i << " is at floor " << elevators[i].getCurrentFloor() << " and is going to floor " << elevators[i].getDestination() << endl;
    }
    return ss.str();
}
