#ifndef USER_H
#define USER_H

#include <iostream>
#include <string>

class Goal;

class User {
public:
    // Both the constructor and setGoal take ownership of the goal.
    User(const std::string& name, double bodyweight, Goal* goal);
    ~User();
    User(const User&) = delete;
    User& operator=(const User&) = delete;

    const std::string& getName() const;
    double getBodyweight() const;
    const Goal* getGoal() const;
    void setGoal(Goal* newGoal);
    void print(std::ostream& out = std::cout) const;

private:
    std::string name;
    double bodyweight;
    Goal* goal;
};

#endif
