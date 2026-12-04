#ifndef ISOLATIONEXERCISE_H
#define ISOLATIONEXERCISE_H

#include "Exercise.h"

// Works one muscle (e.g. Bicep Curl, Leg Extension, etc).
// Inherits name, muscles, sets, and printSummary() from Exercise, and
// supplies its own versions of the three pure virtual functions.
class IsolationExercise : public Exercise {
public:
    IsolationExercise(const std::string& name, const std::vector<std::string>& muscles);

    // "override" makes the compiler check that these really match a virtual
    // function in Exercise, so a typo in the signature becomes an error.
    std::string getType() const override;
    int suggestedRest(const Goal& goal) const override;
    std::string warmupTip() const override;

    // CHANGED: removed the printSummary() override. Exercise now has one
    // shared version, so this class inherits it.
};

#endif
