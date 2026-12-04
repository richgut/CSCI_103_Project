#ifndef EXERCISE_H
#define EXERCISE_H

#include <iostream>
#include <string>
#include <vector>
#include "Set.h"

// CHANGED: removed "using namespace std;" (headers write std:: instead) and
// the unused #include <iomanip>.

class Goal;  // Goal is only used by reference here, so this is enough

// Abstract base class: it has pure virtual functions (= 0), so you can't create
// an Exercise directly, only a CompoundExercise or IsolationExercise.
// Holds what every exercise has in common: the name, the muscles worked, and
// the Sets logged.
class Exercise {
public:
    Exercise(const std::string& name, const std::vector<std::string>& muscles);

    // Virtual destructor: needed because Workout deletes exercises through an
    // Exercise* pointer. Without "virtual", the subclass part wouldn't be cleaned up.
    virtual ~Exercise();

    // CHANGED: these getters return a const reference instead of a copy.
    // That avoids copying the whole string/vector each call, and "const" means
    // the caller can read it but can't change it.
    const std::string& getName() const;
    const std::vector<std::string>& getMuscles() const;

    // Adds one logged set to the end of this exercise's list.
    void addSet(const Set& s);
    const std::vector<Set>& getSets() const;

    // Sum of volume() over all sets
    double totalVolume() const;

    // Pure virtual: each subclass MUST override these. This is where the
    // subclasses behave differently (polymorphism).
    virtual std::string getType() const = 0;                 // "compound" or "isolation"
    virtual int suggestedRest(const Goal& goal) const = 0;   // rest between sets, in seconds
    virtual std::string warmupTip() const = 0;                // shown before the first set

    // Prints the name, type, each set, and the total volume.
    // CHANGED: this used to be pure virtual, and both subclasses had identical
    // copies of it. It's now written once here. It's still virtual, so a
    // subclass can override it if it ever needs different output.
    virtual void printSummary(std::ostream& out) const;

private:
    std::string name;
    std::vector<std::string> muscles;
    std::vector<Set> sets;  // the sets logged for this exercise
};

#endif
