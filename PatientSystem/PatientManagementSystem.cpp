#include "PatientManagementSystem.h"

#include <iostream>
#include <map>
#include <tuple>

#include "Patient.h"
#include "PatientDatabaseLoader.h"
#include "DatabaseToFileAdapter.h"
#include "DatabaseAndFileLoader.h"
#include "IPatientAlertCalculatorStrategy.h"
#include "PACordycepsBrainInfectionStrategy.h"
#include "PAKepralsSyndromeStrategy.h"
#include "PAAndromedaStrainStrategy.h"
#include "Vitals.h"

#include "GPNotificationSystemFacade.h"
#include "HospitalAlertSystemFacade.h"

using namespace std;


PatientManagementSystem::PatientManagementSystem() :
	_patientDatabaseLoader(std::make_unique<DatabaseAndFileLoader>()),
	_hospitalAlertSystem(new HospitalAlertSystemFacade),
	_gpNotificationSystem(new GPNotificationSystemFacade)
{
	_patientDatabaseLoader->initialiseConnection();
}

PatientManagementSystem::~PatientManagementSystem()
{
	_patientDatabaseLoader->closeConnection();

	// clear patient memory
	for (Patient* p : _patients) {
		delete p;
	}
}

void PatientManagementSystem::init()
{
	_patientDatabaseLoader->loadPatients(_patients);
	for (Patient* p : _patients) {
		_patientLookup[p->uid()] = p;
	}

	for (Patient* p : _patients) {
		// add hospital and GP as subscribers to each patient to be notified if their alert level changes
		p->addAlertSubscriber(_hospitalAlertSystem);
		p->addAlertSubscriber(_gpNotificationSystem);
	}
}

void PatientManagementSystem::run()
{
	printWelcomeMessage();

	bool running = true;
	while (running) {
		printMainMenu();
		int option = 0;
		cin >> option;

		// handle basic errors
		if (cin.bad()) {
			cin.clear();
			cin.ignore();
			continue;
		}

		// switch based on the selected option
		switch (option) {
		case 1:
			printPatients();
			break;
		case 2:
			addVitalsRecord();
			break;
		case 3:
			running = false;
			delete _hospitalAlertSystem;
			delete _gpNotificationSystem;
			break;
		}
	}
}

void PatientManagementSystem::addVitalsRecord()
{
	cout << "Patients" << endl;
	printPatients();
	cout << endl;
	cout << "Enter the patient ID to declare vitals for > ";
	
	string pid { "" };
	cin >> pid;
	if (_patientLookup.count(pid)) {
		float bodyTemperature;
		int bloodPressure;
		int heartRate;
		int respitoryRate;

		cout << "enter body temperature: ";
		cin >> bodyTemperature;
		cout << "enter blood pressure: ";
		cin >> bloodPressure;
		cout << "enter heart rate: ";
		cin >> heartRate;
		cout << "enter respitory rate: ";
		cin >> respitoryRate;

		Vitals* v = new Vitals(bodyTemperature, bloodPressure, heartRate, respitoryRate);
		_patientLookup[pid]->addVitals(v);

		// based on the patient's diagnosis, select a calculation strategy
		IPatientAlertCalculatorStrategy* strategy = nullptr;
		switch (_patientLookup[pid]->primaryDiagnosis().front()) {
			case 'C':
				strategy = new PACordycepsBrainInfectionStrategy;
				break;
			case 'K':
				strategy = new PAKepralsSyndromeStrategy;
				break;
			case 'A':
				strategy = new PAAndromedaStrainStrategy;
				break;
		}

		// check new vitals againt the patient's diagnosis
		AlertLevel newAlertLevel = strategy->calculateAlertLevel(_patientLookup[pid]);

		// if the alert level has changed, set the new alert level
		if (newAlertLevel != _patientLookup[pid]->alertLevel()) {
			_patientLookup[pid]->setAlertLevel(newAlertLevel);
		}

		// clean-up strategy pointer
		delete strategy;
	}
	else {
		cout << "Patient not found" << endl;
	}
}

void PatientManagementSystem::printWelcomeMessage() const
{
	cout << "WELCOME TO HEALTHCO 3000" << endl;
	cout << "------------------------" << endl;
}

void PatientManagementSystem::printMainMenu() const
{
	cout << endl << "Select an option:" << endl;
	cout << "1. List patients" << endl;
	cout << "2. Add vitals record" << endl;
	cout << "3. Quit" << endl;
	cout << "> ";
}

void PatientManagementSystem::printPatients() const
{
	for (Patient* p : _patients) {
		std::cout << *p << std::endl;
	}
}
