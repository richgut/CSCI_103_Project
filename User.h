#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

// Forward declaration: User only stores a Goal* pointer, so the full Goal.h
// is only needed in User.cpp.
class Goal;

// ---------------------------------------------------------------------------
// class User
// What it does: the person working out. Stores their name, bodyweight, and
// training goal, and owns (deletes) the Goal object.
// How it ties in:
//   - setupUser() in main.cpp creates the User with "new"; main() deletes it.
//   - runMainMenu() and runWorkoutLoop() receive it by reference.
//   - Workout keeps a pointer to the User but doesn't own or delete it.
//   - runWorkoutLoop() passes *getGoal() to logSets(), and the workout
//     summary uses getGoal() to judge each set and print() for the header.
// ---------------------------------------------------------------------------
class User {
public:
    // Both the constructor and setGoal take ownership of the goal.
    // Called by setupUser() in main.cpp.
    User(const std::string& name, double bodyweight, Goal* goal);
    // Destructor: deletes the goal the User owns. Runs when main() deletes the user.
    ~User();
    // Copying is disabled (= delete). Two Users copying the same Goal* would
    // both try to delete it, which would crash.
    User(const User&) = delete;
    User& operator=(const User&) = delete;

    // getName() and getBodyweight(): not called anywhere yet (print() reads the
    // members directly).
    // getGoal(): read-only access to the goal. Used by runWorkoutLoop() and
    //   the workout summary in main.cpp.
    const std::string& getName() const;
    double getBodyweight() const;
    const Goal* getGoal() const;
    // setGoal(): swaps in a new goal and deletes the old one. Not called yet;
    // ready for a "change goal" menu option.
    void setGoal(Goal* newGoal);
    // print(): one-line description of the user. Defaults to cout. Called by
    // main() after setup and by the workout summary (to the screen and file).
    void print(std::ostream& out = std::cout) const;

private:
    std::string name;
    double bodyweight;
    // goal points to a Goal created with "new" in setupUser(); User deletes it.
    Goal* goal;
};

#endif
