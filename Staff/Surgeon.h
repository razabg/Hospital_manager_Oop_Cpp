#ifndef _SURGEON_H
#define _SURGEON_H

#include <ostream>
#include "Staff/Doctor.h"

class Surgeon : public Doctor
{
private:
    unsigned numberOfSurgeries;

public:
    Surgeon(const std::string &name, Department &dep, const std::string &specialization, unsigned numberOfSurgeries = 0);

    virtual void toOs(std::ostream &os) const;

    unsigned getNumberOfSurgeries() const;
    bool setNumberOfSurgeries(unsigned numberOfSurgeries);
};

#endif
