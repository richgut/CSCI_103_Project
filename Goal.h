#ifndef GOAL_H
#define GOAL_H

#include <string>

class Set;

class Goal {
public:
    explicit Goal(const std::string& name);
    virtual ~Goal();
    const std::string& getName() const;

    virtual int minReps() const = 0;
    virtual int maxReps() const = 0;
    virtual int restSeconds() const = 0;
    virtual std::string judgeSet(const Set& set) const = 0;

private:
    std::string name;
};

class StrengthGoal : public Goal {
public:
    StrengthGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

class HypertrophyGoal : public Goal {
public:
    HypertrophyGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

class EnduranceGoal : public Goal {
public:
    EnduranceGoal();
    int minReps() const override;
    int maxReps() const override;
    int restSeconds() const override;
    std::string judgeSet(const Set& set) const override;
};

#endif
