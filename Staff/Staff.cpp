#include "Staff/Staff.h"

Staff::Staff(const std::string &name, Department &dep) : workerID(++idCounter), department(&dep)
{
    setName(name);
}

void Staff::toOs(std::ostream &os) const
{
}

std::ostream &operator<<(std::ostream &os, const Staff &staffMem)
{
    os << staffMem.name << " (" << staffMem.workerID << ")";
    staffMem.toOs(os);
    return os;
}

const std::string Staff::getName() const
{
    return name;
}

bool Staff::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
       this->name = name;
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