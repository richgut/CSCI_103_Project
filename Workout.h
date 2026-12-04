#ifndef WORKOUT_H
#define WORKOUT_H

#include <cstddef>
#include <vector>

// Forward declarations: Workout only stores pointers to these, so the full
// headers are only needed in Workout.cpp.
class User;
class Exercise;

// ---------------------------------------------------------------------------
// class Workout
// What it does: one workout session. Holds the list of exercises done in it
// and owns them (deletes them when the workout ends).
// How it ties in:
//   - runWorkoutLoop() in main.cpp creates a Workout on the stack, so it's
//     destroyed automatically (deleting its exercises) when the loop returns.
//   - Exercises come from chooseExercise() (or ExerciseLibrary later) and are
//     handed over with addExercise().
//   - The workout summary in main.cpp reads getExercises() and numExercises().
//   - It points to the User but doesn't own them.
// ---------------------------------------------------------------------------
class Workout {
public:
    // The user must outlive this workout.
    // Called by runWorkoutLoop() in main.cpp.
    explicit Workout(User* user);
    // Destructor: deletes every exercise in the list.
    ~Workout();
    // Copying is disabled (= delete). Two Workouts sharing the same Exercise*
    // pointers would both delete them, which would crash.
    Workout(const Workout&) = delete;
    Workout& operator=(const Workout&) = delete;

    // getUser(): not called anywhere yet.
    const User* getUser() const;
    // Pass a newly allocated exercise. On success, the workout owns it.
    bool addExercise(Exercise* exercise);
    // getExercises(): read-only list, used by the workout summary in main.cpp.
    // numExercises(): how many exercises, used by the workout summary.
    // finish(): marks the workout done so no more exercises can be added;
    //   called by runWorkoutLoop() before printing the summary.
    // isFinished(): not called anywhere yet.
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
