#include "Visits/CheckupVisit.h"
#include "Patient.h"
#include "Department.h"
#include "Staff/Staff.h"

CheckupVisit::CheckupVisit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff)
    : Visit(date, patient, department, mainStaff)
{
}

void CheckupVisit::toOs(std::ostream &os) const
{
    os << date << " - Checkup - " << patient->getName() << " at " << department->getName()
       << " (treated by " << mainStaff->getName() << ")";
}
