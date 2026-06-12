#pragma once
#include "Vitals.h"
#include "Patient.h"

class IPatientAlertCalculatorStrategy
{
public:
	virtual AlertLevel calculateAlertLevel(Patient* patient) = 0;
};

