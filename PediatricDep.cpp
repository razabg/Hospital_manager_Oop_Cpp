#include "PediatricDep.h"

PediatricDep::PediatricDep(char *name, int ageLimit) : Department(name), ageLimit(0)
{
    setAgeLimit(ageLimit);
}

void PediatricDep::toOs(std::ostream &os) const
{
    Department::toOs(os);
    os << " [Pediatric, age limit " << ageLimit << "]";
}

int PediatricDep::getAgeLimit() const
{
    return ageLimit;
}

bool PediatricDep::setAgeLimit(int ageLimit)
{
    if (ageLimit < 0)
    {
        return false;
    }

    this->ageLimit = ageLimit;
    return true;
}
