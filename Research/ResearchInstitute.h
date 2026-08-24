#ifndef _RESEARCHINSTITUTE_H
#define _RESEARCHINSTITUTE_H

#include <ostream>
#include <string>
#include <vector>

class Researcher;

class ResearchInstitute
{
protected:
    std::string name;
    std::vector<Researcher*> researchers;

public:
    ResearchInstitute(const std::string &name);

    friend std::ostream &operator<<(std::ostream &os, const ResearchInstitute &institute);
    void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    unsigned getResearcherCount() const;
    Researcher *getResearcherAt(unsigned index) const;
    bool addResearcher(Researcher *researcher);
};

#endif
