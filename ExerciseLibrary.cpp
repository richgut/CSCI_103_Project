#include "ExerciseLibrary.h"
// CHANGED: added these two includes. createExercise() creates both kinds of
// exercise, so it has to see their class definitions or it won't compile.
#include "CompoundExercise.h"
#include "IsolationExercise.h"
#include <fstream>
#include <sstream>

using namespace std;

// Removes spaces, tabs, and Windows "\r" from both ends of a string, so
// "Bench Press, compound, Chest" reads the same as "Bench Press,compound,Chest".
// "static" means this helper is only visible inside this file.
// Used by loadFromFile() below, on each whole line and on each field.
static string trim(const string& text) {
    size_t first = text.find_first_not_of(" \t\r");
    if (first == string::npos) {
        return "";  // the string was all whitespace
    }
    size_t last = text.find_last_not_of(" \t\r");
    return text.substr(first, last - first + 1);
}

// loadFromFile(): reads the exercise data file into the "exercises" list.
// Format: name,type,muscle1,muscle2,... (see ExerciseLibrary.h).
// Returns false and prints the bad line number if anything is wrong.
bool ExerciseLibrary::loadFromFile(const string& filename) {
    ifstream file(filename);
    if (!file) {
        cerr << "Could not open exercise file: " << filename << '\n';
        return false;
    }

    // Read everything into a temporary list first. "exercises" is only
    // replaced at the end, so a bad file never leaves a half-loaded library.
    vector<ExerciseInfo> loaded;
    string line;
    int lineNumber = 0;  // CHANGED: counted so error messages can say which line is wrong

    while (getline(file, line)) {
        ++lineNumber;

        // CHANGED: skip lines that are empty OR only spaces. Before, a line
        // like "   " got through and then rejected the whole file.
        if (trim(line).empty()) continue;

        // CHANGED: fields are now separated by commas instead of spaces.
        // ">>" stops at every space, so a name like "Bench Press" was read
        // as name "Bench" and type "Press", and the file was rejected.
        // getline(row, field, ',') reads up to the next comma instead.
        stringstream row(line);
        string field;
        vector<string> fields;
        while (getline(row, field, ',')) {
            fields.push_back(trim(field));
        }

        // Need at least: name, type, and one muscle.
        if (fields.size() < 3) {
            cerr << filename << " line " << lineNumber
                 << ": expected name,type,muscle(s)\n";
            return false;
        }

        ExerciseInfo info;
        info.name = fields[0];
        info.type = fields[1];
        if (info.name.empty()) {
            cerr << filename << " line " << lineNumber << ": exercise name is empty\n";
            return false;
        }
        if (info.type != "compound" && info.type != "isolation") {
            cerr << filename << " line " << lineNumber << ": type must be compound or isolation, not \""
                 << info.type << "\"\n";
            return false;
        }

        // Everything after the type is a muscle. Skip empty ones, e.g. from a
        // trailing comma at the end of the line.
        for (size_t i = 2; i < fields.size(); ++i) {
            if (!fields[i].empty()) {
                info.muscles.push_back(fields[i]);
            }
        }
        if (info.muscles.empty()) {
            cerr << filename << " line " << lineNumber << ": no muscles listed\n";
            return false;
        }

        loaded.push_back(info);
    }

    // bad() means a real read error (not just reaching the end of the file).
    if (file.bad()) {
        cerr << "Error while reading " << filename << '\n';
        return false;
    }

    exercises = loaded;
    return true;
}

// NOTE: Matching is case-sensitive ("quads" won't find "Quads"), so the menu
// must pass the muscle name exactly as it's written in the data file.
// listByMuscle(): every exercise that works this muscle, e.g. "Quads".
// Meant for building the exercise menu in main.cpp.
vector<ExerciseInfo> ExerciseLibrary::listByMuscle(const string& muscle) const {
    vector<ExerciseInfo> matches;
    for (const ExerciseInfo& info : exercises) {
        for (const string& m : info.muscles) {
            if (m == muscle) {
                matches.push_back(info);
                break;  // found it; don't add the same exercise twice
            }
        }
    }
    return matches;
}

// findByName(): looks up one exercise by its exact name. Returns a pointer
// into the vector, or nullptr if not found. Used by createExercise() below.
const ExerciseInfo* ExerciseLibrary::findByName(const string& name) const {
    for (const ExerciseInfo& info : exercises) {
        if (info.name == name) {
            return &info;  // address of the element inside the vector
        }
    }
    return nullptr;
}

// createExercise(): builds the right subclass for this name using "new".
// The caller owns the result and should pass it to Workout::addExercise().
Exercise* ExerciseLibrary::createExercise(const string& name) const {
    const ExerciseInfo* info = findByName(name);
    if (info == nullptr) {
        return nullptr;
    }

    // loadFromFile() only accepts "compound" or "isolation", so if it isn't
    // compound it must be isolation.
    if (info->type == "compound") {
        return new CompoundExercise(info->name, info->muscles);
    }
    return new IsolationExercise(info->name, info->muscles);
}
