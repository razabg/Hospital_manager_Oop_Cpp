#include "Department.h"
#include <cstring>

Department::Department(char *name) : name(nullptr), staffList(nullptr), staffCount(0), capacity(0)
{
    setName(name);
}

Department::Department(const Department &other) : name(nullptr), staffList(nullptr), staffCount(0), capacity(0)
{
    *this = other;
}

Department::Department(Department &&other) : name(nullptr), staffList(nullptr), staffCount(0), capacity(0)
{
    *this = std::move(other);
}

Department::~Department()
{
    delete [] name;
    delete [] staffList;
}

const Department &Department::operator=(const Department &other)
{
    if (this != &other)
    {
        setName(other.name);

        delete [] staffList;
        staffList = other.capacity ? new Staff*[other.capacity] : nullptr;
        capacity = other.capacity;
        staffCount = other.staffCount;
        for (unsigned i = 0; i < staffCount; ++i)
        {
            staffList[i] = other.staffList[i];
        }
    }

    return *this;
}

const Department &Department::operator=(Department &&other)
{
    if (this != &other)
    {
        delete [] name;
        name = other.name;
        other.name = nullptr;

        delete [] staffList;
        staffList = other.staffList;
        staffCount = other.staffCount;
        capacity = other.capacity;

        other.staffList = nullptr;
    }

    return *this;
}

void Department::toOs(std::ostream &os) const
{
    os << name << " (" << staffCount << " staff members)";
}

std::ostream &operator<<(std::ostream &os, const Department &dep)
{
    dep.toOs(os);
    return os;
}

const char *Department::getName() const
{
    return name;
}

bool Department::setName(char *name)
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

unsigned Department::getStaffCount() const
{
    return staffCount;
}

Staff *Department::getStaffAt(unsigned index) const
{
    if (index >= staffCount)
    {
        return nullptr;
    }

    return staffList[index];
}

bool Department::addStaff(Staff *staff)
{
    if (!staff)
    {
        return false;
    }

    if (staffCount == capacity)
    {
        unsigned newCapacity = capacity == 0 ? 4 : capacity * 2;
        Staff **newList = new Staff*[newCapacity];
        for (unsigned i = 0; i < staffCount; ++i)
        {
            newList[i] = staffList[i];
        }
        delete [] staffList;
        staffList = newList;
        capacity = newCapacity;
    }

    staffList[staffCount++] = staff;
    return true;
}
