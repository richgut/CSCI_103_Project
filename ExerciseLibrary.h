#ifndef EXERCISELIBRARY_H
#define EXERCISELIBRARY_H

#include <string>
#include <vector>
#include "Exercise.h"

// CHANGED: removed "using namespace std;" from this header (it leaked into
// every file that includes it). The header writes std:: instead.

// One row of the exercise data file: what an exercise is, before it's created.
struct ExerciseInfo {
    std::string name;                  // e.g. "Bench Press"
    std::string type;                  // "compound" or "isolation"
    std::vector<std::string> muscles;  // e.g. {"Chest", "Triceps"}
};

// Loads a list of exercises from a text file and creates Exercise objects
// from it, so main.cpp doesn't have to hard-code the menu.
//
// File format: one exercise per line, fields separated by commas:
//   name,type,muscle1,muscle2,...
// For example:
//   Bench Press,compound,Chest,Triceps,Shoulders
//   Bicep Curl,isolation,Biceps
// Blank lines are skipped, and spaces around each field are ignored.
//
// CHANGED: removed the empty constructor and destructor. The compiler
// provides them automatically, and the vector cleans up after itself.
// ---------------------------------------------------------------------------
// class ExerciseLibrary
// How it ties in:
//   - Not used by main.cpp yet. chooseExercise() still has a hard-coded menu;
//     it's meant to be replaced with listByMuscle() + createExercise().
//   - createExercise() returns a new CompoundExercise or IsolationExercise,
//     which would then go to Workout::addExercise() like it does now.
// ---------------------------------------------------------------------------
class ExerciseLibrary {
public:
    // Reads the file. Returns false (and keeps the old list) if the file
    // can't be opened or any line is invalid; prints which line was wrong.
    // CHANGED: all string parameters are now "const std::string&" so they
    // aren't copied on every call.
    bool loadFromFile(const std::string& filename);

    // Every exercise that works this muscle. Matching is case-sensitive.
    std::vector<ExerciseInfo> listByMuscle(const std::string& muscle) const;

    // The exercise with this exact name, or nullptr if there isn't one.
    // The pointer stays valid until loadFromFile() is called again.
    const ExerciseInfo* findByName(const std::string& name) const;

    // Creates a new CompoundExercise or IsolationExercise for this name,
    // or returns nullptr if the name isn't in the library. The caller owns
    // the result (e.g. pass it to Workout::addExercise, which deletes it).
    Exercise* createExercise(const std::string& name) const;

private:
    // Every exercise read from the file. Filled by loadFromFile().
    std::vector<ExerciseInfo> exercises;
};

#endif
