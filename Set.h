#ifndef SET_H
#define SET_H

#include <iostream>
#include <string>

// CHANGED: removed "using namespace std;" from this header. A using-directive
// in a header leaks into every file that includes it, so headers write std::.

// One logged set: reps, weight, and reps in reserve (RIR).
// RIR = how many more reps you could have done before failure (0 = to failure).
// A Set never changes after it's created, so it only has getters.
// ---------------------------------------------------------------------------
// class Set
// What it does: stores the numbers for ONE set you performed.
// How it ties in:
//   - main.cpp's logSets() creates a Set from what the user types, then passes
//     it to Exercise::addSet().
//   - Exercise keeps all of its Sets in a vector<Set> (an Exercise "has" Sets).
//   - Goal::judgeSet() reads getReps() to check the set against the rep range.
//   - The workout summary in main.cpp prints each Set's reps, weight, and RIR,
//     and Exercise::totalVolume() adds up each Set's volume().
// ---------------------------------------------------------------------------
class Set {
public:
    // Constructor: creates a Set. Called by logSets() in main.cpp after the
    // user enters reps, weight, and RIR.
    Set(int reps, double weight, int rir);

    // Getters: read-only access to the private data. Used by operator<< (below),
    // Goal::judgeSet() (reps only), and the workout summary in main.cpp.
    int getReps() const;
    double getWeight() const;  // in lbs
    int getRIR() const;

    // Volume = reps * weight (e.g. 8 reps x 135 lbs = 1080 lbs).
    // Called by Exercise::totalVolume(), which adds this up for every set.
    double volume() const;

    // A tip based on how close to failure the set was (its RIR):
    //   RIR 0-1 -> very close to failure: stop doing sets of this exercise
    //   RIR 2   -> a challenging set
    //   RIR 3+  -> no tip (returns an empty string)
    // Called by logSets() in main.cpp right after each set is logged.
    std::string effortTip() const;

    // Private data: only Set's own functions can use these directly.
    // Everything else goes through the getters above.
private:
    int reps;
    double weight;
    int rir;
};

// Lets you write "cout << set;". Prints e.g. "8 reps x 135 lbs (RIR 2)".
// It doesn't add a newline, so the caller decides how to end the line.
// Called by Exercise::printSummary() to print each set on its own line.
std::ostream& operator<<(std::ostream& out, const Set& s);

#endif
