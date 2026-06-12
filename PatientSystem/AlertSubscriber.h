#pragma once
class Patient;

class AlertSubscriber
{
public:
	virtual void levelHasChanged(Patient* patient) = 0;
};

