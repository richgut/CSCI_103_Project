#include "IsolationExercise.h"
#include "Goal.h"  // needed here (not in the .h) because we call goal.restSeconds()

using namespace std;

// Passes name and muscles up to the Exercise constructor, which stores them.
IsolationExercise::IsolationExercise(const string& name, const vector<string>& muscles)
    : Exercise(name, muscles) {}

string IsolationExercise::getType() const {
    return "isolation";
}

// CHANGED: was a TODO that always returned 0.
// Isolation moves work one smaller muscle, so they need about two thirds
// of the goal's base rest, but never less than 30 seconds:
//   Strength 180s -> 120s, Hypertrophy 90s -> 60s, Endurance 45s -> 30s
int IsolationExercise::suggestedRest(const Goal& goal) const {
    int rest = goal.restSeconds() * 2 / 3;  // multiply first so integer division doesn't round to 0
    return rest < 30 ? 30 : rest;           // same as: if (rest < 30) return 30; else return rest;
}

// CHANGED: used to return an empty string, so no tip was ever shown.
string IsolationExercise::warmupTip() const {
    return "Warm-up tip: do one light set of 15-20 reps to get blood into the muscle.";
}

// CHANGED: printSummary() was removed from this file. It's in Exercise.cpp now.
