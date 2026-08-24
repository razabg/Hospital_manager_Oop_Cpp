
#ifndef _NURSE_H
#define _NURSE_H

#include <ostream>
#include "Staff/Staff.h"

class Nurse : public Staff
{
private:
    int years_of_experience;
public:
    Nurse(const std::string &name, Department &dep, int years = 0);
    int getYearsOfExperience() const;
    bool setYearsOfExperience(int years);
     virtual void toOs(std::ostream &os) const;
};



#endif