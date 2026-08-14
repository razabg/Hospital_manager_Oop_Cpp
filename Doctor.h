#ifndef _DOCTOR_H
#define _DOCTOR_H

#include <ostream>
#include "Staff.h"

class Doctor : public Staff
{
private:
    char *specialization;
public:
    Doctor(char *name, Department &dep, char *specialization);
    Doctor(const Doctor &other);
    Doctor(Doctor &&other);
    ~Doctor();
    const Doctor &operator=(const Doctor &other);
    const Doctor &operator=(Doctor &&other);

    const char *getSpecialization() const;
    bool setSpecialization(char *specialization);

    virtual void toOs(std::ostream &os) const;
};

#endif
