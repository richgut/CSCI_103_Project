#include "Set.h"

using namespace std;  // fine in a .cpp file: it only affects this file

// Member initializer list: copies each parameter into the member of the same name.
Set::Set(int reps, double weight, int rir) : reps(reps), weight(weight), rir(rir) {}

int Set::getReps() const {
    return reps;
}

double Set::getWeight() const {
    return weight;
}

int Set::getRIR() const {
    return rir;
}

// CHANGED: returns the expression directly instead of using a temporary
// variable that had the same name as the function.
double Set::volume() const {
    return reps * weight;  // int * double gives a double
}

// CHANGED (bug fix): this function never returned "out". A function declared
// to return a value that doesn't is undefined behavior and can crash.
// CHANGED: now prints RIR as well, and no longer adds endl (the callers were
// adding their own, which caused blank lines in the output).
ostream& operator<<(ostream& out, const Set& s) {
    out << s.getReps() << " reps x " << s.getWeight() << " lbs (RIR " << s.getRIR() << ")";
    return out;  // returning the stream allows chaining: cout << a << b;
}
