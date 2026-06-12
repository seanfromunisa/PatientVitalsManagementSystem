#pragma once

#include "Patient.h"
#include "AlertSubscriber.h"


class HospitalAlertSystemFacade : public AlertSubscriber {
public:
	HospitalAlertSystemFacade();
	virtual ~HospitalAlertSystemFacade();

	void sendAlertForPatient(Patient* p);
	virtual void levelHasChanged(Patient* patient) override;
};

