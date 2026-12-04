#include "Workout.h"
#include "Exercise.h"
#include <algorithm>

// Constructor: stores the user and starts with no exercises, not finished.
// Called by runWorkoutLoop() in main.cpp.
Workout::Workout(User* user) : user(user), finished(false) {}

// Destructor: deletes each Exercise. Exercise's destructor is virtual, so the
// Compound/Isolation part is cleaned up too. Runs when runWorkoutLoop() returns.
Workout::~Workout() {
    for (Exercise* exercise : exercises) {
        delete exercise;
    }
}

// getUser(): the user doing this workout (read-only).
const User* Workout::getUser() const { return user; }

// addExercise(): takes ownership of an exercise. Returns false, without
// taking ownership, if the workout is finished, the pointer is null, or that
// exact exercise was already added (std::find searches the vector).
// When it returns false, runWorkoutLoop() deletes the exercise itself.
bool Workout::addExercise(Exercise* exercise) {
    if (finished || exercise == nullptr) return false;
    if (std::find(exercises.begin(), exercises.end(), exercise) != exercises.end()) {
        return false;
    }
    exercises.push_back(exercise);
    return true;
}

// Simple getters plus finish(). finish() is called by runWorkoutLoop().
const std::vector<Exercise*>& Workout::getExercises() const { return exercises; }
std::size_t Workout::numExercises() const { return exercises.size(); }
void Workout::finish() { finished = true; }
bool Workout::isFinished() const { return finished; }
