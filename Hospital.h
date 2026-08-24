#ifndef __HOSPITAL_H
#define __HOSPITAL_H

#include <ostream>
#include <string>
#include <vector>
#include "Research/ResearchInstitute.h"
#include "Patient.h"

class Department;
class Researcher;
class Visit;

class Hospital
{
protected:
    std::string name;
    std::vector<Department*> departments;
    std::vector<Patient*> patients;
    std::vector<Visit*> visits;
    ResearchInstitute institute;

public:
    Hospital(const std::string &name, const std::string &instituteName);

    friend std::ostream &operator<<(std::ostream &os, const Hospital &hosp);
    void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    unsigned getDepartmentCount() const;
    Department *getDepartmentAt(unsigned index) const;
    bool addDepartment(const std::string &name);

    bool addNurse(unsigned departmentIndex, const std::string &name, int years);
    bool addDoctor(unsigned departmentIndex, const std::string &name, const std::string &specialization);
    bool addSurgeon(unsigned departmentIndex, const std::string &name, const std::string &specialization, unsigned numberOfSurgeries);
    bool addResearcherDoctor(unsigned departmentIndex, const std::string &name, const std::string &specialization);

    unsigned getPatientCount() const;
    Patient *getPatientAt(unsigned index) const;
    Patient *findPatientById(const std::string &idNumber) const;
    bool addPatient(const std::string &name, const std::string &idNumber, int birthYear, Gender gender);

    unsigned getVisitCount() const;
    Visit *getVisitAt(unsigned index) const;
    bool addCheckupVisit(const std::string &date, const std::string &patientId, unsigned departmentIndex, unsigned staffIndex);
    bool addSurgeryVisit(const std::string &date, const std::string &patientId, unsigned departmentIndex, unsigned staffIndex,
                          int operatingRoomNumber, bool fasting);

    const std::string getInstituteName() const;
    unsigned getResearcherCount() const;
    Researcher *getResearcherAt(unsigned index) const;
    bool addResearcher(const std::string &name);
    bool addArticleToResearcher(unsigned researcherIndex, const std::string &title, const std::string &magazineName,
                                 const std::string &publicationDate);
};

#endif //__HOSPITAL_H
