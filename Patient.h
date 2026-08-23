#ifndef _PATIENT_H
#define _PATIENT_H

#include <ostream>
#include <string>

enum class Gender
{
    Male,
    Female
};

class Patient
{
protected:
    std::string name;
    std::string idNumber;
    int birthYear;
    Gender gender;

public:
    Patient(const std::string &name, const std::string &idNumber, int birthYear, Gender gender);

    friend std::ostream &operator<<(std::ostream &os, const Patient &patient);
    void toOs(std::ostream &os) const;

    const std::string getName() const;
    bool setName(const std::string &name);

    const std::string getIdNumber() const;
    bool setIdNumber(const std::string &idNumber);

    int getBirthYear() const;
    bool setBirthYear(int birthYear);

    Gender getGender() const;
    bool setGender(Gender gender);
};

#endif
