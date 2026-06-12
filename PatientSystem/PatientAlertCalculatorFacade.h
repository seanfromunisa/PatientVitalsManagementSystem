#pragma once
#include "Vitals.h"
#include "PatientAlertLevels.h"

class PatientAlertCalculatorFacade
{
public:
	static AlertLevel checkCordycepsBrainInfection(Vitals* v);
	static AlertLevel checkKepralsSyndrome(int age, Vitals* v);
	static AlertLevel checkAndromedaStrain(Vitals*);
};

