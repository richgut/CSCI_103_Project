#ifndef GOAL_H
#define GOAL_H

#include <string>

// Forward declaration: judgeSet() only takes a Set by reference, so the full
// Set.h is only needed in Goal.cpp.
class Set;

// ---------------------------------------------------------------------------
// class Goal
// What it does: the abstract parent for a training goal. Each goal defines a
// rep range, a base rest time between sets, and how to judge a set.
// How it ties in:
//   - setupUser() in main.cpp creates one of the three subclasses with "new"
//     and gives it to the User, who owns it and deletes it.
//   - runWorkoutLoop() passes the user's goal to logSets().
//   - CompoundExercise/IsolationExercise::suggestedRest() start from
//     restSeconds(); logSets() also falls back to it if an exercise returns 0.
//   - The workout summary in main.cpp calls judgeSet() on every set.
//   - User::print() shows getName().
// ---------------------------------------------------------------------------
class Goal {
public:
    // Constructor: stores the goal's name. "explicit" stops a plain string
    // from being turned into a Goal by accident. Called by the subclass
    // constructors (Goal is abstract, so it's never created directly).
    explicit Goal(const std::string& name);
    // Virtual destructor: User deletes its goal through a Goal* pointer, so
    // this makes sure the right subclass is cleaned up.
    virtual ~Goal();
    // getName(): "Strength", "Hypertrophy", or "Endurance". Used by User::print().
    const std::string& getName() const;

    // Pure virtual (= 0): every subclass must define these.
    // minReps()/maxReps(): the target rep range; used by judgeSet().
    // restSeconds(): base rest between sets; used by suggestedRest() in the
    //   exercise subclasses and by logSets() in main.cpp.
    // judgeSet(): a message saying whether a Set's reps hit the target range;
    //   used by the workout summary in main.cpp.
    virtual int minReps() const = 0;
    virtual int maxReps() const = 0;
    virtual int restSeconds() const = 0;
    virtual std::string judgeSet(const Set& set) const = 0;

    // Private: subclasses set it through the Goal constructor and read it
    // with getName().
private:
    std::string name;
};

// ---------------------------------------------------------------------------
// class StrengthGoal: heavy, low-rep training. 1-5 reps, 180s rest.
// Created by setupUser() in main.cpp when the user picks 1.
// ---------------------------------------------------------------------------
class StrengthGoal : public Goal {
public:
    StrengthGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

// ---------------------------------------------------------------------------
// class HypertrophyGoal: training for muscle size. 6-12 reps, 90s rest.
// Created by setupUser() in main.cpp when the user picks 2.
// ---------------------------------------------------------------------------
class HypertrophyGoal : public Goal {
public:
    HypertrophyGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

// ---------------------------------------------------------------------------
// class EnduranceGoal: light, high-rep training. 15+ reps, 45s rest.
// Created by setupUser() in main.cpp when the user picks 3.
// ---------------------------------------------------------------------------
class EnduranceGoal : public Goal {
public:
    EnduranceGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

#endif
