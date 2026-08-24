#include "Staff/Nurse.h"

Nurse::Nurse(const std::string &name, Department &dep, int years) : Staff(name, dep)
{
    setYearsOfExperience(years);
}

int Nurse::getYearsOfExperience() const
{
    return years_of_experience;
}

bool Nurse::setYearsOfExperience(int years)
{
    if (years < 0)
    {
        return false;
    }
    years_of_experience = years;
    return true;
}

void Nurse::toOs(std::ostream &os) const //fix the problem when we have pointer of Staff pointing to nurse and there is no virtual for global
{
    os << " " << years_of_experience;
}
