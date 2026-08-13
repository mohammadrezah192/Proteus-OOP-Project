#ifndef INDUCTOR_H
#define INDUCTOR_H

#include <QObject>

#include "CircuitComponent.h"
#include "Component.h"

class Inductor : public CircuitComponent , public Component{
public:
    Inductor(double l = 0.001);

    virtual void initializePins() override; // from CircuitComponent

    virtual void makeEquation(VISystem &s) override; // from Component
    virtual void updateState() override; // from Component

    void setL(double _l);
    double getL();

    void setDelta_t(double dt);
    double getCurrent();

private:
    double L = 0; // based on H
    double previousCurrent = 0; // based on A
    double delta_t = 0.001; // based on s
};

#endif // INDUCTOR_H
