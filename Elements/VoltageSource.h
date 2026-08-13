#ifndef VOLTAGESOURCE_H
#define VOLTAGESOURCE_H

#include <QObject>

#include "CircuitComponent.h"
#include "Component.h"

class VoltageSource : public CircuitComponent , public Component{
public:
    VoltageSource(double v = 1.0);

    virtual void initializePins() override; // from CircuitComponent

    virtual void makeEquation(VISystem &s) override; // from Component
    void setV(double _v);

    void setCurrentEquation(int index);
    int getCurrentEquation();

private:
    double V = 1.0; // based on volts
    int currentEquation = -1;
};

#endif // VOLTAGESOURCE_H
