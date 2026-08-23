#ifndef _VISIT_H
#define _VISIT_H

#include <ostream>
#include <string>

class Patient;
class Department;
class Staff;

class Visit
{
protected:
    std::string date;
    Patient *patient;
    Department *department;
    Staff *mainStaff;

public:
    Visit(const std::string &date, Patient *patient, Department *department, Staff *mainStaff);
    virtual ~Visit() = default;

    friend std::ostream &operator<<(std::ostream &os, const Visit &visit);
    virtual void toOs(std::ostream &os) const = 0;

    const std::string getDate() const;
    bool setDate(const std::string &date);

    Patient *getPatient() const;
    Department *getDepartment() const;
    Staff *getMainStaff() const;
};

#endif
