#include <ostream>
#ifndef _STAFF_H
#define _STAFF_H

class Department;

class Staff
{
protected:
    char *name;
    unsigned workerID;
    Department *department;
    static int idCounter;

public:
    Staff(char *name, Department &dep);
    Staff(const Staff &other);
    Staff(Staff &&other);
    virtual ~Staff(); // the class became virtual
    const Staff &operator=(const Staff &other);
    const Staff &operator=(Staff &&other);

    friend std::ostream &operator<<(std::ostream &os, const Staff &staffMem);
    virtual void toOs(std::ostream &os) const;

    const char *getName() const;
    bool setName(char *name);

    unsigned getWorkerID() const;

    Department *getDepartment() const;
    bool setDepartment(Department *department);
};

#endif