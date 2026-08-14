#include "CardiologyDep.h"

CardiologyDep::CardiologyDep(char *name, int bedCount) : Department(name), bedCount(0)
{
    setBedCount(bedCount);
}

void CardiologyDep::toOs(std::ostream &os) const
{
    Department::toOs(os);
    os << " [Cardiology, " << bedCount << " beds]";
}

int CardiologyDep::getBedCount() const
{
    return bedCount;
}

bool CardiologyDep::setBedCount(int bedCount)
{
    if (bedCount < 0)
    {
        return false;
    }

    this->bedCount = bedCount;
    return true;
}
