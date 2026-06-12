#pragma once
#include "AbstractPatientDatabaseLoader.h"
#include "PatientFileLoader.h"
#include <memory>
class DatabaseToFileAdapter : public AbstractPatientDatabaseLoader
{
public:
	DatabaseToFileAdapter();
	virtual ~DatabaseToFileAdapter();

	void initialiseConnection() override;
	void loadPatients(std::vector<Patient*>& patientIn) override;
	void closeConnection() override;
protected:
	std::string _file;
	std::unique_ptr<PatientFileLoader> _fileLoader;
};

