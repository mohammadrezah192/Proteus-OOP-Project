#ifndef RESISTOR_H
#define RESISTOR_H

#include <QObject>

// headers
#include "CircuitComponent.h"
#include "Component.h"

class Resistor : public CircuitComponent , public Component{
public:
    Resistor(double r = 1000);

    virtual void initializePins() override; // from CircuitComponent

    virtual void makeEquation(VISystem &s) override; // from Component

    void setR(double _r);
    double getR();
    double getCurrent();
    void setCurrent(double i);

private:
    double R = 0; // based on ohm
    double current = 0;
};

#endif // RESISTOR_H
