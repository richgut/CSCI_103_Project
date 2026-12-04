#ifndef COMPOUNDEXERCISE_H
#define COMPOUNDEXERCISE_H

#include "Exercise.h"

// Works several muscles at once (e.g. Bench Press, Squat, etc).
// Inherits name, muscles, sets, and printSummary() from Exercise, and
// supplies its own versions of the three pure virtual functions.
// ---------------------------------------------------------------------------
// class CompoundExercise
// What it does: an Exercise that gets longer rest and a ramp-up warm-up.
// How it ties in:
//   - Created by chooseExercise() in main.cpp (Squat) and by
//     ExerciseLibrary::createExercise() for rows whose type is "compound".
//   - Used through Exercise* pointers, so logSets() and the summaries call
//     these functions without knowing it's a CompoundExercise (polymorphism).
// ---------------------------------------------------------------------------
class CompoundExercise : public Exercise {
public:
    // Constructor: passes the name and muscles on to Exercise.
    CompoundExercise(const std::string& name, const std::vector<std::string>& muscles);

    // "override" makes the compiler check that these really match a virtual
    // function in Exercise, so a typo in the signature becomes an error.
    // getType(): "compound". suggestedRest(): the goal's rest plus a third.
    // warmupTip(): advice to do ramp-up sets.
    std::string getType() const override;
    int suggestedRest(const Goal& goal) const override;
    std::string warmupTip() const override;

    // CHANGED: removed the printSummary() override. Exercise now has one
    // shared version, so this class inherits it.
};

#endif
