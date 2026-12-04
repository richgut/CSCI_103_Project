#ifndef EXERCISELIBRARY_H
#define EXERCISELIBRARY_H

#include <string>
#include <vector>
#include "Exercise.h"

// FIX #4: Don't put "using namespace std;" in a header. Every file that
// includes this one gets it too. Write std::string and std::vector here
// instead (the other headers were already changed this way).
using namespace std;

struct ExerciseInfo {
  string name;
  string type;
  vector<string> muscles;
};

class ExerciseLibrary{
  public:
    // CLEANUP: the constructor and destructor do nothing, so both can be deleted.
    ExerciseLibrary();
    ~ExerciseLibrary();
    // FIX #7: pass strings as "const string&" instead of making a copy
    // (here and in the three functions below).
    bool loadFromFile(string filename);
    vector<ExerciseInfo> listByMuscle(string muscle) const;
    const ExerciseInfo* findByName(string name) const;
    Exercise*createExercise(string name) const;
  private:
    vector<ExerciseInfo> exercises;
};

#endif