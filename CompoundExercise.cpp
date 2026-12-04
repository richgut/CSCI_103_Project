#include "CompoundExercise.h"
#include "Goal.h"  // needed here (not in the .h) because we call goal.restSeconds()

using namespace std;

// Passes name and muscles up to the Exercise constructor, which stores them.
CompoundExercise::CompoundExercise(const string& name, const vector<string>& muscles)
    : Exercise(name, muscles) {}

string CompoundExercise::getType() const {
    return "compound";
}

// CHANGED: was a TODO that always returned 0.
// Compound lifts tax several muscles and the nervous system, so they get
// a third more rest than the goal's base:
//   Strength 180s -> 240s, Hypertrophy 90s -> 120s, Endurance 45s -> 60s
int CompoundExercise::suggestedRest(const Goal& goal) const {
    int base = goal.restSeconds();  // virtual: depends on which Goal the user picked
    return base + base / 3;         // integer division: 180 / 3 = 60
}

// CHANGED: used to return an empty string, so no tip was ever shown.
string CompoundExercise::warmupTip() const {
    // Two string literals next to each other are joined into one by the compiler.
    return "Warm-up tip: do 2-3 ramp-up sets (e.g. empty bar, then about 50% and 75% "
           "of your working weight) before your first working set.";
}

// CHANGED: printSummary() was removed from this file. It's in Exercise.cpp now.
