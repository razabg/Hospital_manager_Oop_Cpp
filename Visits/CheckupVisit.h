#ifndef _CHECKUPVISIT_H
#define _CHECKUPVISIT_H

#include <ostream>
#include "Visits/Visit.h"

class CheckupVisit : public Visit
{
public:
    CheckupVisit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff);

    virtual void toOs(std::ostream &os) const;
};

#endif
