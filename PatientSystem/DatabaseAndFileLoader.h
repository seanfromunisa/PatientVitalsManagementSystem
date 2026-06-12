#pragma once
#include "AbstractPatientDatabaseLoader.h"
#include "DatabaseToFileAdapter.h"
#include "PatientDatabaseLoader.h"
#include <memory>
class DatabaseAndFileLoader : public AbstractPatientDatabaseLoader
{
public:
	DatabaseAndFileLoader();
	virtual ~DatabaseAndFileLoader();
	void initialiseConnection() override;
	void loadPatients(std::vector<Patient*>& patientIn) override;
	void closeConnection() override;

protected:
	std::unique_ptr<PatientDatabaseLoader> _databaseLoader;
	std::unique_ptr<DatabaseToFileAdapter> _fileLoader;
};

