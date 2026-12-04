#include "Goal.h"
#include "Set.h"
#include <limits>

Goal::Goal(const std::string& name) : name(name) {}
Goal::~Goal() = default;

const std::string& Goal::getName() const {
    return name;
}

StrengthGoal::StrengthGoal() : Goal("Strength") {}

int StrengthGoal::minReps() const { return 1; }
int StrengthGoal::maxReps() const { return 5; }
int StrengthGoal::restSeconds() const { return 180; }

std::string StrengthGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the strength target of 1-5 reps.";
    if (set.getReps() > maxReps()) return "Above the strength target of 1-5 reps.";
    return "In the strength range (1-5 reps).";
}

HypertrophyGoal::HypertrophyGoal() : Goal("Hypertrophy") {}

int HypertrophyGoal::minReps() const { return 6; }
int HypertrophyGoal::maxReps() const { return 12; }
int HypertrophyGoal::restSeconds() const { return 90; }

std::string HypertrophyGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the hypertrophy target of 6-12 reps.";
    if (set.getReps() > maxReps()) return "Above the hypertrophy target of 6-12 reps.";
    return "In the hypertrophy range (6-12 reps).";
}

EnduranceGoal::EnduranceGoal() : Goal("Endurance") {}

int EnduranceGoal::minReps() const { return 15; }
// All rep counts that fit in a Set are allowed above the minimum.
int EnduranceGoal::maxReps() const { return std::numeric_limits<int>::max(); }
int EnduranceGoal::restSeconds() const { return 45; }

std::string EnduranceGoal::judgeSet(const Set& set) const {
    if (set.getReps() < minReps()) return "Below the endurance target of 15+ reps.";
    return "In the endurance range (15+ reps).";
}
