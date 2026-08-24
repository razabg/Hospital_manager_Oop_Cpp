#include "Staff/ResearcherDoctor.h"

ResearcherDoctor::ResearcherDoctor(const std::string &name, Department &dep, const std::string &specialization)
    : Doctor(name, dep, specialization), Researcher(name)
{
}

const std::string ResearcherDoctor::getName() const
{
    return Doctor::getName();
}

void ResearcherDoctor::toOs(std::ostream &os) const
{
    Doctor::toOs(os);
    Researcher::toOs(os);
}

std::ostream &operator<<(std::ostream &os, const ResearcherDoctor &researcherDoctor)
{
    os << researcherDoctor.getName() << " (" << researcherDoctor.Doctor::getWorkerID() << ")";
    researcherDoctor.toOs(os);
    return os;
}
