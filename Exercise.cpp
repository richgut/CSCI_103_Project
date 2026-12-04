#include "Exercise.h"

using namespace std;

// Constructor: stores the name and muscles; "sets" starts empty. Called by
// the CompoundExercise and IsolationExercise constructors.
Exercise::Exercise(const string& name, const vector<string>& muscles) : name(name), muscles(muscles) {}

// Destructor: runs when Workout's destructor deletes its exercises (or when
// main.cpp deletes an exercise that Workout::addExercise() rejected).
Exercise::~Exercise() {
    // Nothing to delete: sets is a vector of Set objects, not pointers.
    // The vector frees its own memory automatically.
}

// getName(): the exercise's name, e.g. "Squat".
const string& Exercise::getName() const {
    return name;
}

// getMuscles(): the muscles this exercise works. The summary in main.cpp
// uses it to count how many sets each muscle got.
const vector<string>& Exercise::getMuscles() const {
    return muscles;
}

// addSet(): stores one Set. Called by logSets() in main.cpp.
void Exercise::addSet(const Set& s) {
    sets.push_back(s);  // stores a copy of the set
}

// getSets(): every Set logged so far, in order. Read by the workout
// summary in main.cpp.
const vector<Set>& Exercise::getSets() const {
    return sets;
}

// totalVolume(): total lbs lifted for this exercise (the sum of each
// Set::volume()). Used by printSummary() below and the summary in main.cpp.
// CHANGED: uses a range-based for loop. The old "int i < sets.size()" loop
// compared a signed int to an unsigned size, which caused a compiler warning.
double Exercise::totalVolume() const {
    double volume = 0;
    for (const Set& s : sets) {  // "const Set&" reads each set without copying it
        volume += s.volume();
    }
    return volume;
}

// printSummary(): prints this exercise's report to cout or a file. Uses the
// subclass's getType() and Set's operator<< for each set.
// CHANGED: moved here from CompoundExercise and IsolationExercise, which had
// identical copies. Also fixed the output: the name and type ran straight into
// "Set 1:" with no newline, and each set line had a double newline.
//
// Example output:
//   Squat (compound)
//     Set 1: 5 reps x 225 lbs (RIR 1)
//     Total volume: 1125 lbs
void Exercise::printSummary(ostream& out) const {
    // getType() is virtual, so this prints "compound" or "isolation"
    // depending on which subclass this object really is.
    out << getName() << " (" << getType() << ")\n";
    for (size_t i = 0; i < sets.size(); ++i) {  // size_t matches sets.size(), so no warning
        out << "  Set " << i + 1 << ": " << sets[i] << '\n';  // uses Set's operator<<
    }
    out << "  Total volume: " << totalVolume() << " lbs\n";
}
