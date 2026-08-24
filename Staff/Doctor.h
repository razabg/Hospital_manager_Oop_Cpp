#ifndef _DOCTOR_H
#define _DOCTOR_H

#include <ostream>
#include "Staff/Staff.h"

class Doctor : public Staff
{
private:
    std::string specialization;
public:
    Doctor(const std::string &name, Department &dep, const std::string &specialization);

    const std::string getSpecialization() const;
    bool setSpecialization(const std::string &specialization);

    virtual void toOs(std::ostream &os) const;
};

#endif
