#pragma once

#include "Patient.h"
#include "AlertSubscriber.h"


class GPNotificationSystemFacade : public AlertSubscriber {
public:
	GPNotificationSystemFacade();
	virtual ~GPNotificationSystemFacade();

	void sendGPNotificationForPatient(Patient* p);
	virtual void levelHasChanged(Patient* patient) override;
};

