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
// ---------------------------------------------------------------------------
// class Exercise
// What it does: the parent class for every exercise. Stores the exercise's
// name, the muscles it works, and the Sets logged for it.
// How it ties in:
//   - CompoundExercise and IsolationExercise inherit from it and fill in
//     getType(), suggestedRest(), and warmupTip().
//   - main.cpp's chooseExercise() and ExerciseLibrary::createExercise() create
//     those subclasses with "new" and return them as Exercise*.
//   - Workout stores them in a vector<Exercise*>, owns them, and deletes them
//     in its destructor.
//   - main.cpp's logSets() adds Sets to it; the workout summary in main.cpp
//     reads its sets, muscles, and totalVolume().
//   - suggestedRest() takes the user's Goal, so the rest time depends on both
//     the exercise type and the goal.
// ---------------------------------------------------------------------------
class Exercise {
public:
    // Constructor: stores the name and muscle list. Never called directly
    // (Exercise is abstract); the CompoundExercise and IsolationExercise
    // constructors call it.
    Exercise(const std::string& name, const std::vector<std::string>& muscles);

    // Virtual destructor: needed because Workout deletes exercises through an
    // Exercise* pointer. Without "virtual", the subclass part wouldn't be cleaned up.
    virtual ~Exercise();

    // CHANGED: these getters return a const reference instead of a copy.
    // That avoids copying the whole string/vector each call, and "const" means
    // the caller can read it but can't change it.
    // getName(): used by logSets() and both summaries.
    // getMuscles(): used by the summary in main.cpp to count sets per muscle.
    const std::string& getName() const;
    const std::vector<std::string>& getMuscles() const;

    // Adds one logged set to the end of this exercise's list.
    // Called by logSets() in main.cpp each time the user finishes a set.
    void addSet(const Set& s);
    // getSets(): read-only list of every set logged, in order. Used by the
    // workout summary in main.cpp to print each set.
    const std::vector<Set>& getSets() const;

    // Sum of volume() over all sets
    // Calls Set::volume() on each set. Used by printSummary() and the
    // workout summary in main.cpp.
    double totalVolume() const;

    // Pure virtual: each subclass MUST override these. This is where the
    // subclasses behave differently (polymorphism).
    // getType(): called by logSets(), printSummary(), and the summary in main.cpp.
    // suggestedRest(): called by logSets() after each set; uses Goal::restSeconds().
    // warmupTip(): called by logSets() before the first set of the exercise.
    virtual std::string getType() const = 0;                 // "compound" or "isolation"
    virtual int suggestedRest(const Goal& goal) const = 0;   // rest between sets, in seconds
    virtual std::string warmupTip() const = 0;                // shown before the first set

    // Prints the name, type, each set, and the total volume.
    // CHANGED: this used to be pure virtual, and both subclasses had identical
    // copies of it. It's now written once here. It's still virtual, so a
    // subclass can override it if it ever needs different output.
    // Not called yet: main.cpp has its own summary for now. This is ready
    // for WorkoutSummary (which will replace main.cpp's report) to use.
    virtual void printSummary(std::ostream& out) const;

private:
    // Private: other classes, including the subclasses, reach these only
    // through the getters and addSet().
    std::string name;
    std::vector<std::string> muscles;
    std::vector<Set> sets;  // the sets logged for this exercise
};

#endif
