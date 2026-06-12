#include "DatabaseToFileAdapter.h"
#include <string>

using namespace std;

DatabaseToFileAdapter::DatabaseToFileAdapter() :
	_file("patients.txt"),
	_fileLoader(make_unique<PatientFileLoader>())
{
}

DatabaseToFileAdapter::~DatabaseToFileAdapter()
{
}

void DatabaseToFileAdapter::initialiseConnection()
{
}

void DatabaseToFileAdapter::loadPatients(std::vector<Patient*>& patientIn)
{
	vector<Patient*> patients = _fileLoader->loadPatientFile(_file);
	for (Patient* p : patients) {
		patientIn.push_back(p);
	}
}

void DatabaseToFileAdapter::closeConnection()
{
}
