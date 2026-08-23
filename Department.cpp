#include "Department.h"

Department::Department(const std::string &name)
{
    setName(name);
}


void Department::toOs(std::ostream &os) const
{
    os << name << " (" << this->staffList.size() << " staff members)";
}

std::ostream &operator<<(std::ostream &os, const Department &dep)
{
    dep.toOs(os);
    return os;
}

const std::string Department::getName() const
{
    return name;
}

bool Department::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
        this->name = name;
        return true;
    }

    return false;
}

unsigned Department::getStaffCount() const
{
    return this->staffList.size();
}

Staff *Department::getStaffAt(unsigned index) const
{
    if (index >= staffList.size())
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


    this->staffList.push_back(staff);
    return true;
}
