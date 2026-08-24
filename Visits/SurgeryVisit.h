#ifndef _SURGERYVISIT_H
#define _SURGERYVISIT_H

#include <ostream>
#include "Visits/Visit.h"

class SurgeryVisit : public Visit
{
protected:
    int operatingRoomNumber;
    bool fasting;

public:
    SurgeryVisit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff,
                 int operatingRoomNumber, bool fasting);

    virtual void toOs(std::ostream &os) const;

    int getOperatingRoomNumber() const;
    bool setOperatingRoomNumber(int operatingRoomNumber);

    bool isFasting() const;
    bool setFasting(bool fasting);
};

#endif
