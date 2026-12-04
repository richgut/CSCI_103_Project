#include "User.h"
#include "Goal.h"

// Constructor: stores the name, bodyweight, and goal. From here on, the User
// owns the goal. Called by setupUser() in main.cpp.
User::User(const std::string& name, double bodyweight, Goal* goal)
    : name(name), bodyweight(bodyweight), goal(goal) {}

// Destructor: deletes the goal. Goal's destructor is virtual, so the right
// subclass (Strength/Hypertrophy/Endurance) is cleaned up.
User::~User() {
    delete goal;
}

// Simple getters. getGoal() returns a const pointer, so callers can read the
// goal but not change it.
const std::string& User::getName() const { return name; }
double User::getBodyweight() const { return bodyweight; }
const Goal* User::getGoal() const { return goal; }

// setGoal(): replaces the goal and deletes the old one. The check stops it
// from deleting the goal it was just given if both are the same pointer.
void User::setGoal(Goal* newGoal) {
    if (newGoal != goal) {
        delete goal;
        goal = newGoal;
    }
}

// print(): writes e.g. "Rich | Bodyweight: 180 lbs | Goal: Hypertrophy".
// Called by main() and by the workout summary in main.cpp. Prints "None" if
// there's no goal.
void User::print(std::ostream& out) const {
    out << name << " | Bodyweight: " << bodyweight << " lbs | Goal: "
        << (goal ? goal->getName() : "None") << '\n';
}
