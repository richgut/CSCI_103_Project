#ifndef SET_H
#define SET_H

#include <iostream>

// CHANGED: removed "using namespace std;" from this header. A using-directive
// in a header leaks into every file that includes it, so headers write std::.

// One logged set: reps, weight, and reps in reserve (RIR).
// RIR = how many more reps you could have done before failure (0 = to failure).
// A Set never changes after it's created, so it only has getters.
class Set {
public:
    Set(int reps, double weight, int rir);

    int getReps() const;
    double getWeight() const;  // in lbs
    int getRIR() const;

    // Volume = reps * weight (e.g. 8 reps x 135 lbs = 1080 lbs).
    double volume() const;

private:
    int reps;
    double weight;
    int rir;
};

// Lets you write "cout << set;". Prints e.g. "8 reps x 135 lbs (RIR 2)".
// It doesn't add a newline, so the caller decides how to end the line.
std::ostream& operator<<(std::ostream& out, const Set& s);

#endif
