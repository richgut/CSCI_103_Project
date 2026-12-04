#include "Set.h"

using namespace std;

// Set constructor (declared in Set.h). Called by logSets() in main.cpp.
// Member initializer list: copies each parameter into the member of the same name.
Set::Set(int reps, double weight, int rir) : reps(reps), weight(weight), rir(rir) {}

// getReps(): number of reps in this set. Called by operator<< (below),
// Goal::judgeSet() (to compare against the goal's rep range), and the
// workout summary in main.cpp.
int Set::getReps() const {
    return reps;
}

// getWeight(): weight used, in lbs. Called by operator<< (below) and the
// workout summary in main.cpp.
double Set::getWeight() const {
    return weight;
}

// getRIR(): reps in reserve. Called by operator<<  and the workout
// summary in main.cpp. effortTip() reads "rir" directly since it's a member.
int Set::getRIR() const {
    return rir;
}

// volume(): reps x weight for this one set. Called by Exercise::totalVolume().
// CHANGED: returns the expression directly instead of using a temporary
// variable that had the same name as the function.
double Set::volume() const {
    return reps * weight;  // int * double gives a double
}

// effortTip(): advice based on how close to failure the set was. Called by
// logSets() in main.cpp which prints it only when it isn't empty.
// Checks the smaller RIR first: a set with RIR 1 is also "< 4", so if the
// "< 3" check came first, RIR 0-1 would get the wrong tip.
string Set::effortTip() const {
    if (rir < 2) {
        return "Tip: that set was at or near failure (RIR " + to_string(rir) +
               "). Stop sets for this exercise; more sets now mostly add fatigue.";
    }
    if (rir < 4) {
        return "Tip: challenging set (RIR 2). Good effort; one more set like this is fine, "
               "but stop if your form starts to slip.";
    }
    return "";  // RIR 3 or more: no tip
}

// operator<<: prints a Set to any output stream (cout or a file).
// Called by Exercise::printSummary() for each set.
// CHANGED (bug fix): this function never returned "out". A function declared
// to return a value that doesn't is undefined behavior and can crash.
// CHANGED: now prints RIR as well, and no longer adds endl (the callers were
// adding their own, which caused blank lines in the output).
ostream& operator<<(ostream& out, const Set& s) {
    out << s.getReps() << " reps x " << s.getWeight() << " lbs (RIR " << s.getRIR() << ")";
    return out;  // returning the stream allows chaining: cout << a << b;
}
