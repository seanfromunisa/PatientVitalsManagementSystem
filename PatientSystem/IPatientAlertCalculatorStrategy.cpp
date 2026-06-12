#include "IPatientAlertCalculatorStrategy.h"

AlertLevel IPatientAlertCalculatorStrategy::checkCordycepsBrainInfection(Patient* patient)
{
    int RR = patient->vitals().back()->RR();
    if (RR > 20 && RR <= 30) {
        return AlertLevel::Yellow;
    }
    else if (RR > 30 && RR <= 40) {
        return AlertLevel::Orange;
    }
    else if (RR > 40) {
        return AlertLevel::Red;
    }
    else {
        return patient->alertLevel();
	}
}

AlertLevel IPatientAlertCalculatorStrategy::checkKepralsSyndrome(Patient* patient)
{
    int HR = patient->vitals().back()->HR();
    if (patient->age() < 12 && HR > 120) {
        return AlertLevel::Red;
    }
    else if (patient->age() >= 12 && HR > 100) {
        return AlertLevel::Orange;
	}
    else {
        return patient->alertLevel();
    }
}

AlertLevel IPatientAlertCalculatorStrategy::checkAndromedaStrain(Patient* patient)
{
    int BP = patient->vitals().back()->BP();
    if (BP > 110 && BP <= 130) {
        return AlertLevel::Yellow;
    }
    else if (BP > 130 && BP <= 140) {
        return AlertLevel::Orange;
    }
    else if (BP > 140) {
        return AlertLevel::Red;
    }
    else {
        return patient->alertLevel();
    }
}
