#include "Visits/SurgeryVisit.h"
#include "Patient.h"
#include "Department.h"
#include "Staff/Staff.h"

SurgeryVisit::SurgeryVisit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff,
                            int operatingRoomNumber, bool fasting)
    : Visit(date, patient, department, mainStaff)
{
    setOperatingRoomNumber(operatingRoomNumber);
    setFasting(fasting);
}

void SurgeryVisit::toOs(std::ostream &os) const
{
    os << date << " - Surgery - " << patient->getName() << " at " << department->getName()
       << " (treated by " << mainStaff->getName() << "), OR " << operatingRoomNumber
       << ", fasting: " << (fasting ? "yes" : "no");
}

int SurgeryVisit::getOperatingRoomNumber() const
{
    return operatingRoomNumber;
}

bool SurgeryVisit::setOperatingRoomNumber(int operatingRoomNumber)
{
    if (operatingRoomNumber <= 0)
    {
        return false;
    }

    this->operatingRoomNumber = operatingRoomNumber;
    return true;
}

bool SurgeryVisit::isFasting() const
{
    return fasting;
}

bool SurgeryVisit::setFasting(bool fasting)
{
    this->fasting = fasting;
    return true;
}
