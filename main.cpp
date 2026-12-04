#include "CompoundExercise.h"
#include "Goal.h"
#include "IsolationExercise.h"
#include "User.h"
#include "Workout.h"
#include <fstream>
#include <limits>
#include <map>

using namespace std;

// Menu choices are integers, but weights can include a decimal point.
template <typename Number>
bool readNumber(const string& prompt, Number low, Number high, Number& value) {
    while (true) {
        cout << prompt;
        cin >> value;
        if (cin.fail()) {
            if (cin.eof() || cin.bad()) return false;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            string restOfLine;
            if (!cin.eof()) getline(cin, restOfLine);
            if (restOfLine.find_first_not_of(" \t\r") == string::npos &&
                value >= low && value <= high) {
                return true;
            }
        }
        cout << "Invalid entry. Enter a number in the requested range.\n";
    }
}

User* setupUser() {
    string name;
    do {
        cout << "Your name: ";
        if (!getline(cin, name)) return nullptr;
    } while (name.find_first_not_of(" \t\r") == string::npos);

    double weight;
    int choice;
    if (!readNumber("Bodyweight in lbs (greater than 0): ",
                    numeric_limits<double>::denorm_min(), numeric_limits<double>::max(),
                    weight)) return nullptr;
    if (!readNumber("Goal (1 Strength, 2 Hypertrophy, 3 Endurance): ", 1, 3, choice)) {
        return nullptr;
    }

    Goal* goal;
    if (choice == 1) goal = new StrengthGoal();
    else if (choice == 2) goal = new HypertrophyGoal();
    else goal = new EnduranceGoal();
    return new User(name, weight, goal);
}

// Temporary choices until ExerciseLibrary can list and create exercises.
Exercise* chooseExercise() {
    int group, choice;
    if (!readNumber("Muscle group (1 Legs, 2 Arms): ", 1, 2, group)) return nullptr;
    if (group == 1) {
        if (!readNumber("Exercise (1 Squat, 2 Leg Extension): ", 1, 2, choice)) {
            return nullptr;
        }
        if (choice == 1) return new CompoundExercise("Squat", {"Quads", "Glutes"});
        return new IsolationExercise("Leg Extension", {"Quads"});
    }
    if (!readNumber("Exercise (1 Bicep Curl): ", 1, 1, choice)) return nullptr;
    return new IsolationExercise("Bicep Curl", {"Biceps"});
}

bool logSets(Exercise& exercise, const Goal& goal) {
    cout << exercise.getName() << " (" << exercise.getType() << ")\n";
    string tip = exercise.warmupTip();
    if (!tip.empty()) cout << tip << '\n';

    int anotherSet = 1;
    while (anotherSet == 1) {
        int reps, rir;
        double weight;
        if (!readNumber("Reps (1 or more): ", 1, numeric_limits<int>::max(), reps) ||
            !readNumber("Weight in lbs (0 or more): ", 0.0, numeric_limits<double>::max(), weight) ||
            !readNumber("Reps in reserve (0 or more): ", 0, numeric_limits<int>::max(), rir)) {
            return false;
        }
        exercise.addSet(Set(reps, weight, rir));
        int seconds = exercise.suggestedRest(goal);
        if (seconds <= 0) seconds = goal.restSeconds();
        cout << "Suggested rest: " << seconds << " seconds.\n";
        if (!readNumber("Another set (1 Yes, 2 No)? ", 1, 2, anotherSet)) return false;
    }
    return true;
}

// Ethan's WorkoutSummary will replace this report.
void printSummary(ostream& out, const Workout& workout, const User& user) {
    out << "\nWorkout summary\n";
    user.print(out);
    size_t totalSets = 0;
    double volume = 0;
    map<string, size_t> setsByMuscle;

    for (const Exercise* exercise : workout.getExercises()) {
        out << exercise->getName() << " (" << exercise->getType() << ")\n";
        vector<Set> sets = exercise->getSets();
        for (size_t i = 0; i < sets.size(); ++i) {
            const Set& set = sets[i];
            out << "  Set " << i + 1 << ": " << set.getReps() << " reps x "
                << set.getWeight() << " lbs (RIR " << set.getRIR() << "). "
                << user.getGoal()->judgeSet(set) << '\n';
        }
        totalSets += sets.size();
        volume += exercise->totalVolume();
        for (const string& muscle : exercise->getMuscles()) {
            setsByMuscle[muscle] += sets.size();
        }
    }
    out << "Exercises: " << workout.numExercises() << " | Total sets: " << totalSets
        << " | Total volume: " << volume << " lbs\n";
    for (const auto& entry : setsByMuscle) {
        out << "  " << entry.first << ": " << entry.second << (entry.second == 1 ? " set\n" : " sets\n");
    }
}

void runWorkoutLoop(User& user) {
    Workout workout(&user);
    int anotherExercise = 1;
    while (anotherExercise == 1) {
        Exercise* exercise = chooseExercise();
        if (exercise == nullptr) return;
        if (!workout.addExercise(exercise)) {
            delete exercise;
            return;
        }
        if (!logSets(*exercise, *user.getGoal())) return;
        if (!readNumber("Another exercise (1 Yes, 2 Finish)? ", 1, 2, anotherExercise)) return;
    }
    workout.finish();
    printSummary(cout, workout, user);
    ofstream file("workout_summary.txt", ios::app);
    if (file) printSummary(file, workout, user);
    file.close();
    if (file) cout << "Saved to workout_summary.txt\n";
    else cerr << "Could not save to workout_summary.txt\n";
}

void runMainMenu(User& user) {
    int choice;
    while (readNumber("\nMain menu (1 Start workout, 2 Quit): ", 1, 2, choice)) {
        if (choice == 2) return;
        runWorkoutLoop(user);
    }
}

int main() {
    User* user = setupUser();
    if (user != nullptr) {
        user->print();
        runMainMenu(*user);
        delete user;
    }
    return 0;
}
