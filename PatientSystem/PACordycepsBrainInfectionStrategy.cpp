#include "PACordycepsBrainInfectionStrategy.h"

AlertLevel PACordycepsBrainInfectionStrategy::calculateAlertLevel(Patient* patient)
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
