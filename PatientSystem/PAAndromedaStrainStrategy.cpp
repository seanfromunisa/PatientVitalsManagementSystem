#include "PAAndromedaStrainStrategy.h"

AlertLevel PAAndromedaStrainStrategy::calculateAlertLevel(Patient* patient)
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
