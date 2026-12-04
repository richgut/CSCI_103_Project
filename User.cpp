#include "User.h"
#include "Goal.h"

User::User(const std::string& name, double bodyweight, Goal* goal)
    : name(name), bodyweight(bodyweight), goal(goal) {}

User::~User() {
    delete goal;
}

const std::string& User::getName() const { return name; }
double User::getBodyweight() const { return bodyweight; }
const Goal* User::getGoal() const { return goal; }

void User::setGoal(Goal* newGoal) {
    if (newGoal != goal) {
        delete goal;
        goal = newGoal;
    }
}

void User::print(std::ostream& out) const {
    out << name << " | Bodyweight: " << bodyweight << " lbs | Goal: "
        << (goal ? goal->getName() : "None") << '\n';
}
