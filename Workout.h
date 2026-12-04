#ifndef WORKOUT_H
#define WORKOUT_H

#include <cstddef>
#include <vector>

class User;
class Exercise;

class Workout {
public:
    // The user must outlive this workout.
    explicit Workout(User* user);
    ~Workout();
    Workout(const Workout&) = delete;
    Workout& operator=(const Workout&) = delete;

    const User* getUser() const;
    // Pass a newly allocated exercise. On success, the workout owns it.
    bool addExercise(Exercise* exercise);
    const std::vector<Exercise*>& getExercises() const;
    std::size_t numExercises() const;
    void finish();
    bool isFinished() const;

private:
    User* user;
    std::vector<Exercise*> exercises;
    bool finished;
};

#endif
