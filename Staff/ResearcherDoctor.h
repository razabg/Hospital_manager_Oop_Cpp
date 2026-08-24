#ifndef _RESEARCHERDOCTOR_H
#define _RESEARCHERDOCTOR_H

#include <ostream>
#include "Staff/Doctor.h"
#include "Research/Researcher.h"

class ResearcherDoctor : public Doctor, public Researcher
{
public:
    ResearcherDoctor(const std::string &name, Department &dep, const std::string &specialization);

    const std::string getName() const;
    friend std::ostream &operator<<(std::ostream &os, const ResearcherDoctor &researcherDoctor);
    virtual void toOs(std::ostream &os) const;
};

#endif
