#ifndef CAPACITOR_H
#define CAPACITOR_H

#include <QObject>

#include "CircuitComponent.h"
#include "Component.h"

class Capacitor : public CircuitComponent , public Component{
public:
    Capacitor(double c = 1e-6);

    virtual void initializePins() override; // from CircuitComponent

    virtual void makeEquation(VISystem &s) override; // from Component class
    virtual void updateState() override; // from Component class
    void setC(double _c);
    double getC();

    void setDelta_t(double dt);
    double getVoltage();

private:
    double C = 0; // based on F
    double previousVoltage = 0; // voltage of capacitor at previous delta t
    double delta_t = 0.001; // based on s
};

#endif // CAPACITOR_H
