#include <ostream>
#include <string>
#ifndef _STAFF_H
#define _STAFF_H

class Department;

class Staff
{
protected:
    std::string name;
    unsigned workerID;
    Department *department;
    static int idCounter;

public:
    Staff(const std::string &name, Department &dep);
    virtual ~Staff() = default;

    friend std::ostream &operator<<(std::ostream &os, const Staff &staffMem);
    virtual void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    unsigned getWorkerID() const;

    Department *getDepartment() const;
    bool setDepartment(Department *department);
};

#endif