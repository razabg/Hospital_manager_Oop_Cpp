#ifndef __DEPARTMENT_H
#define __DEPARTMENT_H

#include <ostream>
#include <string>
#include <vector>

class Staff;

class Department
{
protected:
    std::string name;
    std::vector<Staff*>staffList;
    

public:
    Department(const std::string &name);

    friend std::ostream &operator<<(std::ostream &os, const Department &dep);
    virtual void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    unsigned getStaffCount() const;
    Staff *getStaffAt(unsigned index) const;
    bool addStaff(Staff *staff);
};

#endif //__DEPARTMENT_H
