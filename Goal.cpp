#include "Goal.h"
#include "Set.h"
#include <limits>

// Goal constructor: stores the name. Called by each subclass constructor below.
Goal::Goal(const std::string& name) : name(name) {}
// "= default" asks the compiler to write the (empty) destructor. It's still
// virtual because it's declared virtual in Goal.h.
Goal::~Goal() = default;

// getName(): the goal's display name. Called by User::print().
const std::string& Goal::getName() const {
    return name;
}

// ----- StrengthGoal -----
// Constructor: passes "Strength" up to Goal's constructor.
StrengthGoal::StrengthGoal() : Goal("Strength") {}

// Target range 1-5 reps and 180s base rest. minReps()/maxReps() are used by
// judgeSet() below; restSeconds() is used by the exercises' suggestedRest().
int StrengthGoal::minReps() const { return 1; }
int StrengthGoal::maxReps() const { return 5; }
int StrengthGoal::restSeconds() const { return 180; }

// judgeSet(): compares the set's reps (Set::getReps()) to the 1-5 range.
// Called by the workout summary in main.cpp for each set.
std::string StrengthGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the strength target of 1-5 reps.";
    if (set.getReps() > maxReps()) return "Above the strength target of 1-5 reps.";
    return "In the strength range (1-5 reps).";
}

// ----- HypertrophyGoal -----
// Constructor: passes "Hypertrophy" up to Goal's constructor.
HypertrophyGoal::HypertrophyGoal() : Goal("Hypertrophy") {}

// Target range 6-12 reps and 90s base rest.
int HypertrophyGoal::minReps() const { return 6; }
int HypertrophyGoal::maxReps() const { return 12; }
int HypertrophyGoal::restSeconds() const { return 90; }

// judgeSet(): compares the set's reps to the 6-12 range.
// Called by the workout summary in main.cpp for each set.
std::string HypertrophyGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the hypertrophy target of 6-12 reps.";
    if (set.getReps() > maxReps()) return "Above the hypertrophy target of 6-12 reps.";
    return "In the hypertrophy range (6-12 reps).";
}

// ----- EnduranceGoal -----
// Constructor: passes "Endurance" up to Goal's constructor.
EnduranceGoal::EnduranceGoal() : Goal("Endurance") {}

// Target is 15 or more reps, with 45s base rest.
int EnduranceGoal::minReps() const { return 15; }
// All rep counts that fit in a Set are allowed above the minimum.
int EnduranceGoal::maxReps() const { return std::numeric_limits<int>::max(); }
int EnduranceGoal::restSeconds() const { return 45; }

// judgeSet(): only checks the minimum, since there's no upper limit.
// Called by the workout summary in main.cpp for each set.
std::string EnduranceGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the endurance target of 15+ reps.";
    return "In the endurance range (15+ reps).";
}
