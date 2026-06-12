#include "DatabaseAndFileLoader.h"

using namespace std;

DatabaseAndFileLoader::DatabaseAndFileLoader() :
	_databaseLoader(make_unique<PatientDatabaseLoader>()),
	_fileLoader(make_unique<DatabaseToFileAdapter>())
{
}

DatabaseAndFileLoader::~DatabaseAndFileLoader()
{
}

void DatabaseAndFileLoader::initialiseConnection()
{
}

void DatabaseAndFileLoader::loadPatients(std::vector<Patient*>& patientIn)
{
	// load patients from both loaders, database and file, into the patient vector
	_databaseLoader->loadPatients(patientIn);
	_fileLoader->loadPatients(patientIn);
}

void DatabaseAndFileLoader::closeConnection()
{
}
