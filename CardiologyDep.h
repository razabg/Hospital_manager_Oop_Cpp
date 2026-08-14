#ifndef _CARDIOLOGYDEP_H
#define _CARDIOLOGYDEP_H

#include "Department.h"

class CardiologyDep : public Department
{
private:
    int bedCount;

public:
    CardiologyDep(char *name, int bedCount);

    virtual void toOs(std::ostream &os) const;

    int getBedCount() const;
    bool setBedCount(int bedCount);
};

#endif
