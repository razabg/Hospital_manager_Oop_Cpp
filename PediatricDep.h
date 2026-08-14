#ifndef _PEDIATRICDEP_H
#define _PEDIATRICDEP_H

#include "Department.h"

class PediatricDep : public Department
{
private:
    int ageLimit;

public:
    PediatricDep(char *name, int ageLimit);

    virtual void toOs(std::ostream &os) const;

    int getAgeLimit() const;
    bool setAgeLimit(int ageLimit);
};

#endif
