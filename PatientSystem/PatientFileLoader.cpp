#include "PatientFileLoader.h"

#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

#include "Patient.h"
#include "Vitals.h"

using namespace std;

std::vector<Patient*> PatientFileLoader::loadPatientFile(const std::string& file)
{
	vector<Patient*> patients{};

    std::ifstream inFile(file);
    if (inFile.is_open()) {

        // establish a string to read each line
        string line;

        // read through each line in the file
        while (getline(inFile, line)) {

            // establish a vector of patient details and a string to load each detail into, for each patient
            vector<string> loadedDetails;
            string detail("");
            for (char& c : line) {

                // seperate details by the distinct seperator characters
                if (c != '|' && c != ';') {
                    detail += c;
                }

                // if a seperator is read, push the detail into the loaded detail vector and reset
                else {
					loadedDetails.push_back(detail);
                    detail = "";
                }
            }

            // if the final detail has not been pushed, push to loaded detail vector
            if (detail != "") {
                loadedDetails.push_back(detail);
			}

			// patient first and last name are seperated and loaded into strings
            string firstName;
			string lastName;
            string patientNames("");

			// go through the patient name, one character at a time, declaring the last name at the comma
            for (char& c : loadedDetails[1]) {
                if (c != ',') {
                    patientNames += c;
                }
                else {
					lastName = patientNames;
					patientNames = "";
                }
			}

			// the remaining string is the first name
            firstName = patientNames;

            // initialise a birthday from a string, as used in PatientDatabaseLoader.cpp
            tm t{ };
            std::istringstream ss(loadedDetails[2]);
            ss >> std::get_time(&t, "%d-%m-%Y");

            // a new patient is created using the loaded details
            Patient* p = new Patient(firstName, lastName, t);

            // checking the first letter of the loaded diagnosis, the matching diagnosis is added to the patient
            switch (loadedDetails[3][0]) {
            case 'C':
                p->addDiagnosis(Diagnosis::CORDYCEPS_BRAIN_INFECTION);
                break;
            case 'K':
                p->addDiagnosis(Diagnosis::KEPRALS_SYNDROME);
                break;
            case 'A':
                p->addDiagnosis(Diagnosis::ANDROMEDA_STRAIN);
                break;
            }

            // similarly to the details loading process, vitals are loaded by seperating details by the seperator characters
            for (int i = 4; i < loadedDetails.size(); i++) {
                string vitalDetail("");
                vector<string> vitalDetails;
                for (char& c : loadedDetails[i]) {
                    if (c != ',') {
                        vitalDetail += c;
                    }
                    else {
                        vitalDetails.push_back(vitalDetail);
                        vitalDetail = "";
                    }
                }

                if (vitalDetail != "") {
                    vitalDetails.push_back(vitalDetail);
                }

                // a new vitals record is created using the loaded details and added to the patient
                Vitals* v = new Vitals(
                    stof(vitalDetails[0]),
                    stoi(vitalDetails[1]),
                    stoi(vitalDetails[2]),
                    stoi(vitalDetails[3])
                );

                p->addVitals(v);
            }

            // the patient is added to the patients vector
            patients.push_back(p);
        }
    }

    return patients;
}
