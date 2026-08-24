#include "Staff/Surgeon.h"

Surgeon::Surgeon(const std::string &name, Department &dep, const std::string &specialization, unsigned numberOfSurgeries)
    : Doctor(name, dep, specialization)
{
    setNumberOfSurgeries(numberOfSurgeries);
}

void Surgeon::toOs(std::ostream &os) const
{
    Doctor::toOs(os);
    os << " (surgeon, " << numberOfSurgeries << " surgeries)";
}

unsigned Surgeon::getNumberOfSurgeries() const
{
    return numberOfSurgeries;
}

bool Surgeon::setNumberOfSurgeries(unsigned numberOfSurgeries)
{
    this->numberOfSurgeries = numberOfSurgeries;
    return true;
}
