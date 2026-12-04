#ifndef ISOLATIONEXERCISE_H
#define ISOLATIONEXERCISE_H

#include "Exercise.h"

// Works one muscle (e.g. Bicep Curl, Leg Extension, etc).
// Inherits name, muscles, sets, and printSummary() from Exercise, and
// supplies its own versions of the three pure virtual functions.
// ---------------------------------------------------------------------------
// class IsolationExercise
// What it does: an Exercise that gets shorter rest and a light warm-up set.
// How it ties in:
//   - Created by chooseExercise() in main.cpp (Leg Extension, Bicep Curl) and
//     by ExerciseLibrary::createExercise() for rows whose type is "isolation".
//   - Used through Exercise* pointers, so logSets() and the summaries call
//     these functions without knowing it's an IsolationExercise (polymorphism).
// ---------------------------------------------------------------------------
class IsolationExercise : public Exercise {
public:
    // Constructor: passes the name and muscles on to Exercise.
    IsolationExercise(const std::string& name, const std::vector<std::string>& muscles);

    // "override" makes the compiler check that these really match a virtual
    // function in Exercise, so a typo in the signature becomes an error.
    // getType(): "isolation". suggestedRest(): two thirds of the goal's rest,
    // at least 30s. warmupTip(): advice to do one light set.
    std::string getType() const override;
    int suggestedRest(const Goal& goal) const override;
    std::string warmupTip() const override;

    // CHANGED: removed the printSummary() override. Exercise now has one
    // shared version, so this class inherits it.
};

#endif
