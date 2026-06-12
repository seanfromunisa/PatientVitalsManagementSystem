#pragma once
#include "IPatientAlertCalculatorStrategy.h"
class PAKepralsSyndromeStrategy : public IPatientAlertCalculatorStrategy
{
	public:
		virtual AlertLevel calculateAlertLevel(Patient* patient) override;
};

