#include <iostream>
#include <limits>
#include "Hospital.h"
#include "Department.h"
#include "Staff/Staff.h"
#include "Staff/Doctor.h"
#include "Staff/Surgeon.h"
#include "Staff/ResearcherDoctor.h"
#include "Staff/Nurse.h"
#include "Patient.h"
#include "Visits/Visit.h"
#include "Research/Researcher.h"

static std::string readLine(const std::string &prompt)
{
    std::string value;
    std::cout << prompt;
    std::getline(std::cin, value);
    return value;
}

static int readInt(const std::string &prompt)
{
    int value;
    std::cout << prompt;
    std::cin >> value;
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return value;
}

static bool readYesNo(const std::string &prompt)
{
    std::string answer = readLine(prompt + " (y/n): ");
    return !answer.empty() && (answer[0] == 'y' || answer[0] == 'Y');
}

static void seedHospital(Hospital &hospital)
{
    hospital.addDepartment("Cardiology");
    hospital.addDepartment("Pediatrics");

    hospital.addDoctor(0, "Dr. Cohen", "Cardiology");
    hospital.addSurgeon(1, "Dr. Levy", "Pediatric Surgery", 12);
    hospital.addResearcherDoctor(0, "Dr. Mizrahi", "Cardiac Research");
    hospital.addNurse(0, "Dana Levi", 5);

    hospital.addResearcher("Prof. Katz");
    hospital.addArticleToResearcher(0, "Heart Health Trends", "Med Journal", "01/01/2020");

    hospital.addPatient("Yossi Israeli", "123456789", 1990, Gender::Male);
    hospital.addCheckupVisit("01/01/2026", "123456789", 0, 0);
}

static void printMenu()
{
    std::cout << "\n--- Hospital Menu ---\n"
              << "1. Add department\n"
              << "2. Add nurse\n"
              << "3. Add doctor\n"
              << "4. Add visit\n"
              << "5. Add researcher\n"
              << "6. Add article to researcher\n"
              << "7. Display all patients in a department\n"
              << "8. Display all medical staff\n"
              << "9. Display all researchers\n"
              << "10. Display all surgeons\n"
              << "11. Search patient by ID\n"
              << "12. Exit\n"
              << "Choice: ";
}

static void listDepartments(const Hospital &hospital)
{
    for (unsigned i = 0; i < hospital.getDepartmentCount(); ++i)
    {
        std::cout << i << ". " << *hospital.getDepartmentAt(i) << "\n";
    }
}

static void listStaffInDepartment(const Department &dep)
{
    for (unsigned i = 0; i < dep.getStaffCount(); ++i)
    {
        std::cout << i << ". " << *dep.getStaffAt(i) << "\n";
    }
}

static void addDepartmentMenu(Hospital &hospital)
{
    std::string name = readLine("Department name: ");
    if (!hospital.addDepartment(name))
    {
        std::cout << "Failed to add department.\n";
    }
}

static void addNurseMenu(Hospital &hospital)
{
    if (hospital.getDepartmentCount() == 0)
    {
        std::cout << "No departments yet.\n";
        return;
    }

    listDepartments(hospital);
    unsigned depIndex = readInt("Department index: ");
    std::string name = readLine("Nurse name: ");
    int years = readInt("Years of experience: ");

    if (!hospital.addNurse(depIndex, name, years))
    {
        std::cout << "Failed to add nurse.\n";
    }
}

static void addDoctorMenu(Hospital &hospital)
{
    if (hospital.getDepartmentCount() == 0)
    {
        std::cout << "No departments yet.\n";
        return;
    }

    listDepartments(hospital);
    unsigned depIndex = readInt("Department index: ");
    std::string name = readLine("Doctor name: ");
    std::string specialization = readLine("Specialization: ");

    bool isSurgeon = readYesNo("Is this doctor a surgeon");
    if (isSurgeon)
    {
        int numberOfSurgeries = readInt("Number of surgeries performed: ");
        if (!hospital.addSurgeon(depIndex, name, specialization, numberOfSurgeries))
        {
            std::cout << "Failed to add surgeon.\n";
        }
        return;
    }

    bool isResearcher = readYesNo("Is this doctor also a researcher");
    if (isResearcher)
    {
        if (!hospital.addResearcherDoctor(depIndex, name, specialization))
        {
            std::cout << "Failed to add researcher-doctor.\n";
        }
        return;
    }

    if (!hospital.addDoctor(depIndex, name, specialization))
    {
        std::cout << "Failed to add doctor.\n";
    }
}

static void addVisitMenu(Hospital &hospital)
{
    std::string id = readLine("Patient ID: ");
    Patient *patient = hospital.findPatientById(id);

    if (!patient)
    {
        std::cout << "No existing patient with that ID, enter details:\n";
        std::string name = readLine("Name: ");
        int birthYear = readInt("Birth year: ");
        bool isMale = readYesNo("Male");
        hospital.addPatient(name, id, birthYear, isMale ? Gender::Male : Gender::Female);
    }

    if (hospital.getDepartmentCount() == 0)
    {
        std::cout << "No departments yet.\n";
        return;
    }

    listDepartments(hospital);
    unsigned depIndex = readInt("Department index: ");
    Department *dep = hospital.getDepartmentAt(depIndex);
    if (!dep || dep->getStaffCount() == 0)
    {
        std::cout << "Invalid department, or department has no staff.\n";
        return;
    }

    listStaffInDepartment(*dep);
    unsigned staffIndex = readInt("Treating staff member index: ");
    std::string date = readLine("Visit date: ");

    bool isSurgery = readYesNo("Is this visit for a surgery");
    bool added;
    if (isSurgery)
    {
        int operatingRoomNumber = readInt("Operating room number: ");
        bool fasting = readYesNo("Is the patient fasting");
        added = hospital.addSurgeryVisit(date, id, depIndex, staffIndex, operatingRoomNumber, fasting);
    }
    else
    {
        added = hospital.addCheckupVisit(date, id, depIndex, staffIndex);
    }

    if (!added)
    {
        std::cout << "Failed to add visit.\n";
    }
}

static void addResearcherMenu(Hospital &hospital)
{
    std::string name = readLine("Researcher name: ");
    if (!hospital.addResearcher(name))
    {
        std::cout << "Failed to add researcher.\n";
    }
}

static void addArticleMenu(Hospital &hospital)
{
    if (hospital.getResearcherCount() == 0)
    {
        std::cout << "No researchers yet.\n";
        return;
    }

    for (unsigned i = 0; i < hospital.getResearcherCount(); ++i)
    {
        std::cout << i << ". " << *hospital.getResearcherAt(i) << "\n";
    }

    unsigned researcherIndex = readInt("Researcher index: ");
    std::string title = readLine("Article title: ");
    std::string magazine = readLine("Magazine name: ");
    std::string date = readLine("Publication date: ");

    if (!hospital.addArticleToResearcher(researcherIndex, title, magazine, date))
    {
        std::cout << "Failed to add article.\n";
    }
}

static void displayPatientsInDepartmentMenu(const Hospital &hospital)
{
    if (hospital.getDepartmentCount() == 0)
    {
        std::cout << "No departments yet.\n";
        return;
    }

    listDepartments(hospital);
    unsigned depIndex = readInt("Department index: ");
    Department *dep = hospital.getDepartmentAt(depIndex);
    if (!dep)
    {
        std::cout << "Invalid department.\n";
        return;
    }

    bool found = false;
    for (unsigned i = 0; i < hospital.getVisitCount(); ++i)
    {
        Visit *visit = hospital.getVisitAt(i);
        if (visit->getDepartment() == dep)
        {
            std::cout << *visit->getPatient() << "\n";
            found = true;
        }
    }

    if (!found)
    {
        std::cout << "No patients recorded for this department.\n";
    }
}

static void displayAllStaffMenu(const Hospital &hospital)
{
    for (unsigned i = 0; i < hospital.getDepartmentCount(); ++i)
    {
        Department *dep = hospital.getDepartmentAt(i);
        for (unsigned j = 0; j < dep->getStaffCount(); ++j)
        {
            std::cout << *dep->getStaffAt(j) << "\n";
        }
    }
}

static void displayAllResearchersMenu(const Hospital &hospital)
{
    for (unsigned i = 0; i < hospital.getResearcherCount(); ++i)
    {
        std::cout << *hospital.getResearcherAt(i) << "\n";
    }
}

static void displayAllSurgeonsMenu(const Hospital &hospital)
{
    for (unsigned i = 0; i < hospital.getDepartmentCount(); ++i)
    {
        Department *dep = hospital.getDepartmentAt(i);
        for (unsigned j = 0; j < dep->getStaffCount(); ++j)
        {
            Surgeon *surgeon = dynamic_cast<Surgeon*>(dep->getStaffAt(j));
            if (surgeon)
            {
                std::cout << *surgeon << "\n";
            }
        }
    }
}

static void searchPatientMenu(const Hospital &hospital)
{
    std::string id = readLine("Patient ID: ");
    Patient *patient = hospital.findPatientById(id);
    if (!patient)
    {
        std::cout << "No patient found with that ID.\n";
        return;
    }

    std::cout << *patient << "\n";

    for (unsigned i = 0; i < hospital.getVisitCount(); ++i)
    {
        Visit *visit = hospital.getVisitAt(i);
        if (visit->getPatient() == patient)
        {
            std::cout << *visit << "\n";
        }
    }
}

int main()
{
    Hospital hospital("City Hospital", "City Research Institute");
    seedHospital(hospital);

    int choice = 0;
    while (choice != 12)
    {
        printMenu();
        choice = readInt("");

        switch (choice)
        {
        case 1:
            addDepartmentMenu(hospital);
            break;
        case 2:
            addNurseMenu(hospital);
            break;
        case 3:
            addDoctorMenu(hospital);
            break;
        case 4:
            addVisitMenu(hospital);
            break;
        case 5:
            addResearcherMenu(hospital);
            break;
        case 6:
            addArticleMenu(hospital);
            break;
        case 7:
            displayPatientsInDepartmentMenu(hospital);
            break;
        case 8:
            displayAllStaffMenu(hospital);
            break;
        case 9:
            displayAllResearchersMenu(hospital);
            break;
        case 10:
            displayAllSurgeonsMenu(hospital);
            break;
        case 11:
            searchPatientMenu(hospital);
            break;
        case 12:
            std::cout << "Goodbye.\n";
            break;
        default:
            std::cout << "Invalid choice.\n";
            break;
        }
    }

    return 0;
}
