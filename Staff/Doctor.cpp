#include "Staff/Doctor.h"

Doctor::Doctor(const std::string &name, Department &dep, const std::string &specialization) : Staff(name, dep)
{
    setSpecialization(specialization);
}

void Doctor::toOs(std::ostream &os) const
{
    os << " " << specialization;
}

const std::string Doctor::getSpecialization() const
{
    return specialization;
}

bool Doctor::setSpecialization(const std::string &specialization)
{
    if (specialization.length() > 0 && specialization.length() < 25)
    {
        this->specialization = specialization;
        return true;
    }

    return false;
}
