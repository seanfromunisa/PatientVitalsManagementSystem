#pragma once
#include "Vitals.h"
#include "PatientAlertLevels.h"

class IPatientAlertCalculatorStrategy
{
public:
	static AlertLevel checkCordycepsBrainInfection(Vitals* v);
	static AlertLevel checkKepralsSyndrome(int age, Vitals* v);
	static AlertLevel checkAndromedaStrain(Vitals*);
};

