#include "Visits/Visit.h"

Visit::Visit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff)
    : patient(patient), department(department), mainStaff(mainStaff)
{
    setDate(date);
}

std::ostream &operator<<(std::ostream &os, const Visit &visit)
{
    visit.toOs(os);
    return os;
}

const std::string Visit::getDate() const
{
    return date;
}

bool Visit::setDate(const std::string &date)
{
    if (date.length() > 0 && date.length() < 25)
    {
        this->date = date;
        return true;
    }

    return false;
}

Patient *Visit::getPatient() const
{
    return patient;
}

Department *Visit::getDepartment() const
{
    return department;
}

Staff *Visit::getMainStaff() const
{
    return mainStaff;
}
