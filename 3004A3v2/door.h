#ifndef DOOR_H
#define DOOR_H


class Door
{
private:
    bool open;
    bool obstructed;
    int obstructionCount = 0; //used to track how many time steps a door has been obstructed for
public:
    //constructor
    Door();

    //getters
    bool isOpen();
    bool isObstructed();
    int getObstructionCount();

    //setters
    void setObstructed(bool);
    void incObstructionCount();
    void openDoor();
    void closeDoor();
};

#endif // DOOR_H
