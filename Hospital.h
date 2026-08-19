#ifndef __HOSPITAL_H
#define __HOSPITAL_H

#include <ostream>

class Department;

class Hospital
{
protected:
    char *name;
    Department **depList;
    unsigned depCount;
    unsigned capacity;

public:
    Hospital(char *name);
    Hospital(const Hospital &other);
    Hospital(Hospital &&other);
    ~Hospital();
    const Hospital &operator=(const Hospital &other);
    const Hospital &operator=(Hospital &&other);

    friend std::ostream &operator<<(std::ostream &os, const Hospital &hosp);
    void toOs(std::ostream &os) const;

    const char *getName() const;
    bool setName(char *name);

    unsigned getDepartmentCount() const;
    Department *getDepartmentAt(unsigned index) const;
    bool addDepartment(Department *dep);
};

#endif //__HOSPITAL_H
