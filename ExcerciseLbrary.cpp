

#include "ExerciseLibrary.h"
// FIX #1: Missing includes. createExercise() uses CompoundExercise and
// IsolationExercise, so this won't compile without:
//   #include "CompoundExercise.h"
//   #include "IsolationExercise.h"
#include <fstream>
#include <sstream>
using namespace std;
// CLEANUP: empty constructor/destructor aren't needed; delete both.
ExerciseLibrary::ExerciseLibrary() {

}
ExerciseLibrary::~ExerciseLibrary(){

}

bool ExerciseLibrary::loadFromFile(string filename) {
  ifstream file(filename);
  if (!file) {
    return false;
  }
  vector<ExerciseInfo> loaded;
  string line;

  // FIX #6: Any bad line makes the whole load fail with no message. Keep a
  // line counter and print which line was bad before each "return false".
  while (getline(file, line)){
    // FIX #5: A line with only spaces (e.g. "   ") isn't empty, so it gets
    // through here and then fails below, rejecting the whole file. Use:
    //   if (line.find_first_not_of(" \t\r") == string::npos) continue;
    if (line.empty()) continue;

    stringstream row(line);
    ExerciseInfo info;

    // FIX #3: ">>" reads one word at a time, so "Bench Press compound Chest"
    // stores name="Bench" and type="Press", and the file is rejected.
    // Use a comma-separated file ("Bench Press,compound,Chest,Triceps") and
    // read each field with getline(row, field, ',').
    if (!(row >> info.name >> info.type)) {
      return false;
    }
    if (info.type!= "compound" && info.type != "isolation") {
      return false;
    }
    string muscle;
    while(row >> muscle){
      info.muscles.push_back(muscle);
    }
    if (info.muscles.empty()) {
      return false;
    }
    loaded.push_back(info);
  }

  if (file.bad()) {
    return false;
  }
  exercises = loaded;
  return true;
}

// NOTE: Matching is case-sensitive ("quads" won't find "Quads"), so the menu
// must pass the muscle name exactly as it's written in the data file.
vector<ExerciseInfo> ExerciseLibrary::listByMuscle(string muscle) const {
  vector<ExerciseInfo> matches;
  for (unsigned int i = 0; i <exercises.size(); i++){
    for (unsigned int j = 0; j <exercises[i].muscles.size(); j++) {
      if (exercises[i].muscles[j] == muscle) {
        matches.push_back(exercises[i]);
        break;
      }
    }
    
  }
  return matches;
}

const ExerciseInfo* ExerciseLibrary::findByName(string name) const {
  for (unsigned int i = 0; i < exercises.size(); i++) {
    if (exercises[i].name == name) {
      return &exercises[i];
    }
  }
  return nullptr;
}

Exercise* ExerciseLibrary::createExercise(string name) const {
  const ExerciseInfo* info = findByName(name);
  if (info == nullptr) {
    return nullptr;
  }

  if (info->type == "compound") {
    return new CompoundExercise(info->name, info->muscles);

  }
  return new IsolationExercise(info->name, info->muscles);
}