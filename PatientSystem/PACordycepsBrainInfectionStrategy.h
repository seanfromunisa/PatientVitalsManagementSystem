#pragma once
#include "IPatientAlertCalculatorStrategy.h"
class PACordycepsBrainInfectionStrategy : public IPatientAlertCalculatorStrategy
{
	public:
		virtual AlertLevel calculateAlertLevel(Patient* patient) override;
};

