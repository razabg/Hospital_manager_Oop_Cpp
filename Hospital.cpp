#include "hospital.h"
#include "Department.h"
#include <cstring>

Hospital::Hospital(char *name) : name(nullptr), depList(nullptr), depCount(0), capacity(0)
{
    setName(name);
}

Hospital::Hospital(const Hospital &other) : name(nullptr), depList(nullptr), depCount(0), capacity(0)
{
    *this = other;
}

Hospital::Hospital(Hospital &&other) : name(nullptr), depList(nullptr), depCount(0), capacity(0)
{
    *this = std::move(other);
}

Hospital::~Hospital()
{
    delete [] name;
    delete [] depList;
}

const Hospital &Hospital::operator=(const Hospital &other)
{
    if (this != &other)
    {
        setName(other.name);

        delete [] depList;
        depList = other.capacity ? new Department*[other.capacity] : nullptr;
        capacity = other.capacity;
        depCount = other.depCount;
        for (unsigned i = 0; i < depCount; ++i)
        {
            depList[i] = other.depList[i];
        }
    }

    return *this;
}

const Hospital &Hospital::operator=(Hospital &&other)
{
    if (this != &other)
    {
        delete [] name;
        name = other.name;
        other.name = nullptr;

        delete [] depList;
        depList = other.depList;
        depCount = other.depCount;
        capacity = other.capacity;

        other.depList = nullptr;
    }

    return *this;
}

void Hospital::toOs(std::ostream &os) const
{
    os << name << " (" << depCount << " departments)";
}

std::ostream &operator<<(std::ostream &os, const Hospital &hosp)
{
    hosp.toOs(os);
    return os;
}

const char *Hospital::getName() const
{
    return name;
}

bool Hospital::setName(char *name)
{
    int len = strlen(name);
    if (len > 0 && len < 25)
    {
        delete [] this->name;
        this->name = strdup(name);
        return true;
    }

    return false;
}

unsigned Hospital::getDepartmentCount() const
{
    return depCount;
}

Department *Hospital::getDepartmentAt(unsigned index) const
{
    if (index >= depCount)
    {
        return nullptr;
    }

    return depList[index];
}

bool Hospital::addDepartment(Department *dep)
{
    if (!dep)
    {
        return false;
    }

    if (depCount == capacity)
    {
        unsigned newCapacity = capacity == 0 ? 4 : capacity * 2;
        Department **newList = new Department*[newCapacity];
        for (unsigned i = 0; i < depCount; ++i)
        {
            newList[i] = depList[i];
        }
        delete [] depList;
        depList = newList;
        capacity = newCapacity;
    }

    depList[depCount++] = dep;
    return true;
}
