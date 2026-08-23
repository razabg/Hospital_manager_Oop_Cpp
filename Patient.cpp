#include "Patient.h"

Patient::Patient(const std::string &name, const std::string &idNumber, int birthYear, Gender gender)
{
    setName(name);
    setIdNumber(idNumber);
    setBirthYear(birthYear);
    setGender(gender);
}

void Patient::toOs(std::ostream &os) const
{
    os << name << " (ID " << idNumber << ", born " << birthYear << ", "
       << (gender == Gender::Male ? "Male" : "Female") << ")";
}

std::ostream &operator<<(std::ostream &os, const Patient &patient)
{
    patient.toOs(os);
    return os;
}

const std::string Patient::getName() const
{
    return name;
}

bool Patient::setName(const std::string &name)
{
    if (name.length() > 0 && name.length() < 25)
    {
        this->name = name;
        return true;
    }

    return false;
}

const std::string Patient::getIdNumber() const
{
    return idNumber;
}

bool Patient::setIdNumber(const std::string &idNumber)
{
    if (idNumber.length() > 0 && idNumber.length() < 15)
    {
        this->idNumber = idNumber;
        return true;
    }

    return false;
}

int Patient::getBirthYear() const
{
    return birthYear;
}

bool Patient::setBirthYear(int birthYear)
{
    if (birthYear <= 0)
    {
        return false;
    }

    this->birthYear = birthYear;
    return true;
}

Gender Patient::getGender() const
{
    return gender;
}

bool Patient::setGender(Gender gender)
{
    this->gender = gender;
    return true;
}
