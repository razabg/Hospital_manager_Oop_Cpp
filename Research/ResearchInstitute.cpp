#include "Research/ResearchInstitute.h"
#include "Research/Researcher.h"

ResearchInstitute::ResearchInstitute(const std::string &name)
{
    setName(name);
}

void ResearchInstitute::toOs(std::ostream &os) const
{
    os << name << " (" << researchers.size() << " researchers)";
}

std::ostream &operator<<(std::ostream &os, const ResearchInstitute &institute)
{
    institute.toOs(os);
    return os;
}

const std::string ResearchInstitute::getName() const
{
    return name;
}

bool ResearchInstitute::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
        this->name = name;
        return true;
    }

    return false;
}

unsigned ResearchInstitute::getResearcherCount() const
{
    return researchers.size();
}

Researcher *ResearchInstitute::getResearcherAt(unsigned index) const
{
    if (index >= researchers.size())
    {
        return nullptr;
    }

    return researchers[index];
}

bool ResearchInstitute::addResearcher(Researcher *researcher)
{
    if (!researcher)
    {
        return false;
    }

    researchers.push_back(researcher);
    return true;
}
