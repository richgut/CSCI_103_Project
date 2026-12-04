#include "Workout.h"
#include "Exercise.h"
#include <algorithm>

Workout::Workout(User* user) : user(user), finished(false) {}

Workout::~Workout() {
    for (Exercise* exercise : exercises) {
        delete exercise;
    }
}

const User* Workout::getUser() const { return user; }

bool Workout::addExercise(Exercise* exercise) {
    if (finished || exercise == nullptr) return false;
    if (std::find(exercises.begin(), exercises.end(), exercise) != exercises.end()) {
        return false;
    }
    exercises.push_back(exercise);
    return true;
}

const std::vector<Exercise*>& Workout::getExercises() const { return exercises; }
std::size_t Workout::numExercises() const { return exercises.size(); }
void Workout::finish() { finished = true; }
bool Workout::isFinished() const { return finished; }
