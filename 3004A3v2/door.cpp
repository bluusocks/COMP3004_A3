#include "door.h"

Door::Door()
{
    open = false;
    obstructed = false;
}

bool Door::isOpen(){ return open; }

bool Door::isObstructed() {return obstructed; }

int Door::getObstructionCount() { return obstructionCount; }

void Door::setObstructed(bool yn) { obstructed = yn; }

void Door::incObstructionCount() {
    obstructionCount++;
    if(obstructionCount >=4) obstructionCount = 0; //simulates the alert being sent if it's obstructed a lot
}

void Door::openDoor(){ open = true; }

void Door::closeDoor(){ open = false; }
