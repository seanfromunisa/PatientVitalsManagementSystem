#pragma once
#include "Vitals.h"
#include "Patient.h"

class IPatientAlertCalculatorStrategy
{
public:
	static AlertLevel checkCordycepsBrainInfection(Patient* patient);
	static AlertLevel checkKepralsSyndrome(Patient* patient);
	static AlertLevel checkAndromedaStrain(Patient* patient);
};

