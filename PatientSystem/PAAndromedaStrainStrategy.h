#pragma once
#include "IPatientAlertCalculatorStrategy.h"
class PAAndromedaStrainStrategy : public IPatientAlertCalculatorStrategy
{
	public:
		virtual AlertLevel calculateAlertLevel(Patient* patient) override;
};

