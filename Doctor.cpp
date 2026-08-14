#include "Doctor.h"
#include <cstring>

Doctor::Doctor(char *name, Department &dep, char *specialization) : Staff(name, dep), specialization(nullptr)
{
    setSpecialization(specialization);
}

Doctor::Doctor(const Doctor &other) : Staff(other), specialization(nullptr)
{
    setSpecialization(other.specialization); // avoid use assignment op here because it will do redundant allocation
}

Doctor::Doctor(Doctor &&other) : Staff(other), specialization(nullptr)
{
    *this = std::move(other);
}

Doctor::~Doctor()
{
    delete[] specialization;
}

const Doctor &Doctor::operator=(const Doctor &other)
{
    if (this != &other)
    {
        Staff::operator=(other);
        delete[] specialization;
        specialization = other.specialization ? strdup(other.specialization) : nullptr;
    }

    return *this;
}

const Doctor &Doctor::operator=(Doctor &&other)
{
    if (this != &other)
    {
        Staff::operator=(std::move(other)); // use move otherwise it will go to copy
        delete[] specialization;
        specialization = other.specialization;
        other.specialization = nullptr;
    }

    return *this;
}

void Doctor::toOs(std::ostream &os) const
{
    os << " " << specialization;
}

const char *Doctor::getSpecialization() const
{
    return specialization;
}

bool Doctor::setSpecialization(char *specialization)
{
    int len = strlen(specialization);
    if (len > 0 && len < 25)
    {
        delete[] this->specialization;
        this->specialization = strdup(specialization);
        return true;
    }

    return false;
}
