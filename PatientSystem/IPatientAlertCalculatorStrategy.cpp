#include "IPatientAlertCalculatorStrategy.h"

AlertLevel IPatientAlertCalculatorStrategy::checkCordycepsBrainInfection(Vitals* v)
{
    if (v->RR() > 20 && v->RR() <= 30) {
        return AlertLevel::Yellow;
    }
    else if (v->RR() > 30 && v->RR() <= 40) {
        return AlertLevel::Orange;
    }
    else if (v->RR() > 40) {
        return AlertLevel::Red;
    }
    else {
        return AlertLevel::Green;
	}
}

AlertLevel IPatientAlertCalculatorStrategy::checkKepralsSyndrome(int age, Vitals* v)
{
    if (age < 12 && v->HR() > 120) {
        return AlertLevel::Red;
    }
    else if (age >= 12 && v->HR() > 100) {
        return AlertLevel::Orange;
	}
    return AlertLevel();
}

AlertLevel IPatientAlertCalculatorStrategy::checkAndromedaStrain(Vitals*)
{
    return AlertLevel();
}
