#include "PAKepralsSyndromeStrategy.h"

AlertLevel PAKepralsSyndromeStrategy::calculateAlertLevel(Patient* patient)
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
