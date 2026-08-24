#include "Hospital.h"
#include "Department.h"
#include "Staff/Nurse.h"
#include "Staff/Doctor.h"
#include "Staff/Surgeon.h"
#include "Staff/ResearcherDoctor.h"
#include "Research/Researcher.h"
#include "Research/Article.h"
#include "Visits/Visit.h"
#include "Visits/CheckupVisit.h"
#include "Visits/SurgeryVisit.h"

Hospital::Hospital(const std::string &name, const std::string &instituteName) : institute(instituteName)
{
    setName(name);
}

void Hospital::toOs(std::ostream &os) const
{
    os << name << " (" << departments.size() << " departments)";
}

std::ostream &operator<<(std::ostream &os, const Hospital &hosp)
{
    hosp.toOs(os);
    return os;
}

const std::string Hospital::getName() const
{
    return name;
}

bool Hospital::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
        this->name = name;
        return true;
    }

    return false;
}

unsigned Hospital::getDepartmentCount() const
{
    return departments.size();
}

Department *Hospital::getDepartmentAt(unsigned index) const
{
    if (index >= departments.size())
    {
        return nullptr;
    }

    return departments[index];
}

bool Hospital::addDepartment(const std::string &name)
{
    departments.push_back(new Department(name));
    return true;
}

bool Hospital::addNurse(unsigned departmentIndex, const std::string &name, int years)
{
    Department *dep = getDepartmentAt(departmentIndex);
    if (!dep)
    {
        return false;
    }

    return dep->addStaff(new Nurse(name, *dep, years));
}

bool Hospital::addDoctor(unsigned departmentIndex, const std::string &name, const std::string &specialization)
{
    Department *dep = getDepartmentAt(departmentIndex);
    if (!dep)
    {
        return false;
    }

    return dep->addStaff(new Doctor(name, *dep, specialization));
}

bool Hospital::addSurgeon(unsigned departmentIndex, const std::string &name, const std::string &specialization,
                           unsigned numberOfSurgeries)
{
    Department *dep = getDepartmentAt(departmentIndex);
    if (!dep)
    {
        return false;
    }

    return dep->addStaff(new Surgeon(name, *dep, specialization, numberOfSurgeries));
}

bool Hospital::addResearcherDoctor(unsigned departmentIndex, const std::string &name, const std::string &specialization)
{
    Department *dep = getDepartmentAt(departmentIndex);
    if (!dep)
    {
        return false;
    }

    ResearcherDoctor *researcherDoctor = new ResearcherDoctor(name, *dep, specialization);
    dep->addStaff(researcherDoctor);
    return institute.addResearcher(researcherDoctor);
}

unsigned Hospital::getPatientCount() const
{
    return patients.size();
}

Patient *Hospital::getPatientAt(unsigned index) const
{
    if (index >= patients.size())
    {
        return nullptr;
    }

    return patients[index];
}

Patient *Hospital::findPatientById(const std::string &idNumber) const
{
    for (unsigned i = 0; i < patients.size(); ++i)
    {
        if (patients[i]->getIdNumber() == idNumber)
        {
            return patients[i];
        }
    }

    return nullptr;
}

bool Hospital::addPatient(const std::string &name, const std::string &idNumber, int birthYear, Gender gender)
{
    if (findPatientById(idNumber))
    {
        return false;
    }

    patients.push_back(new Patient(name, idNumber, birthYear, gender));
    return true;
}

unsigned Hospital::getVisitCount() const
{
    return visits.size();
}

Visit *Hospital::getVisitAt(unsigned index) const
{
    if (index >= visits.size())
    {
        return nullptr;
    }

    return visits[index];
}

bool Hospital::addCheckupVisit(const std::string &date, const std::string &patientId, unsigned departmentIndex,
                                unsigned staffIndex)
{
    Patient *patient = findPatientById(patientId);
    Department *dep = getDepartmentAt(departmentIndex);
    if (!patient || !dep)
    {
        return false;
    }

    Staff *mainStaff = dep->getStaffAt(staffIndex);
    if (!mainStaff)
    {
        return false;
    }

    visits.push_back(new CheckupVisit(date, patient, dep, mainStaff));
    return true;
}

bool Hospital::addSurgeryVisit(const std::string &date, const std::string &patientId, unsigned departmentIndex,
                                unsigned staffIndex, int operatingRoomNumber, bool fasting)
{
    Patient *patient = findPatientById(patientId);
    Department *dep = getDepartmentAt(departmentIndex);
    if (!patient || !dep)
    {
        return false;
    }

    Staff *mainStaff = dep->getStaffAt(staffIndex);
    if (!mainStaff)
    {
        return false;
    }

    visits.push_back(new SurgeryVisit(date, patient, dep, mainStaff, operatingRoomNumber, fasting));
    return true;
}

const std::string Hospital::getInstituteName() const
{
    return institute.getName();
}

unsigned Hospital::getResearcherCount() const
{
    return institute.getResearcherCount();
}

Researcher *Hospital::getResearcherAt(unsigned index) const
{
    return institute.getResearcherAt(index);
}

bool Hospital::addResearcher(const std::string &name)
{
    return institute.addResearcher(new Researcher(name));
}

bool Hospital::addArticleToResearcher(unsigned researcherIndex, const std::string &title, const std::string &magazineName,
                                       const std::string &publicationDate)
{
    Researcher *researcher = institute.getResearcherAt(researcherIndex);
    if (!researcher)
    {
        return false;
    }

    *researcher += Article(title, magazineName, publicationDate);
    return true;
}
