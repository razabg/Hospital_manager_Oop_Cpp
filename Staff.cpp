#include "Staff.h"
#include <cstring>

Staff::Staff(char *name,Department& dep) :name(nullptr), workerID(++idCounter) ,department(&dep)
{
    setName(name);
}

Staff::Staff(const Staff &other) : name(nullptr), workerID(0), department(nullptr)
{
   *this = other;
}

Staff::Staff(Staff &&other) : name(nullptr), workerID(0), department(nullptr)
{
    *this = std::move(other);
}

Staff::~Staff()
{
    delete []name;
}

const Staff &Staff::operator=(const Staff &other) 
{
    if (this != &other)
    {
        delete []name;
        name = strdup(other.name);
        department = other.department;
        workerID = ++idCounter;
    }
    
   return *this;
}

const Staff &Staff::operator=(Staff &&other)
{
     if (this != &other)
    {
        delete []name;
        name = other.name;
        department = other.department;
        workerID = other.workerID;

        other.name = nullptr;
    }
    
   return *this;
}

void Staff::toOs(std::ostream &os) const
{
}

std::ostream &operator<<(std::ostream &os, const Staff &staffMem)
{
    os << staffMem.name << staffMem.workerID << std::endl;
    staffMem.toOs(os);
    return os;
}

const char *Staff::getName() const
{
    return name;
}

bool Staff::setName(char *name)
{
    int len = strlen(name);
    if (len > 0 && len < 25)
    {
        delete [] this->name;
        this->name = strdup(name);
        return true;
    }

    return false;
}

unsigned Staff::getWorkerID() const
{
    return workerID;
}


Department *Staff::getDepartment() const
{
    return department;
}

bool Staff::setDepartment(Department *department)
{
    if (!department)
    {
        return false;
    }
    this->department = department;
    return true;
}

int Staff::idCounter = 0;