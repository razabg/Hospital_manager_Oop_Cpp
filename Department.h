#ifndef __DEPARTMENT_H
#define __DEPARTMENT_H

#include <ostream>

class Staff;

class Department
{
protected:
    char *name;
    Staff **staffList;
    unsigned staffCount;
    unsigned capacity;

public:
    Department(char *name);
    Department(const Department &other);
    Department(Department &&other);
    virtual ~Department();
    const Department &operator=(const Department &other);
    const Department &operator=(Department &&other);

    friend std::ostream &operator<<(std::ostream &os, const Department &dep);
    virtual void toOs(std::ostream &os) const;

    const char *getName() const;
    bool setName(char *name);

    unsigned getStaffCount() const;
    Staff *getStaffAt(unsigned index) const;
    bool addStaff(Staff *staff);
};

#endif //__DEPARTMENT_H
