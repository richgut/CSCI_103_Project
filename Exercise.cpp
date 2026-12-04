#include "Exercise.h"

using namespace std;  // fine in a .cpp file: it only affects this file

Exercise::Exercise(const string& name, const vector<string>& muscles) : name(name), muscles(muscles) {}

Exercise::~Exercise() {
    // Nothing to delete: sets is a vector of Set objects, not pointers.
    // The vector frees its own memory automatically.
}

const string& Exercise::getName() const {
    return name;
}

const vector<string>& Exercise::getMuscles() const {
    return muscles;
}

void Exercise::addSet(const Set& s) {
    sets.push_back(s);  // stores a copy of the set
}

const vector<Set>& Exercise::getSets() const {
    return sets;
}

// CHANGED: uses a range-based for loop. The old "int i < sets.size()" loop
// compared a signed int to an unsigned size, which caused a compiler warning.
double Exercise::totalVolume() const {
    double volume = 0;
    for (const Set& s : sets) {  // "const Set&" reads each set without copying it
        volume += s.volume();
    }
    return volume;
}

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
