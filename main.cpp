// ---------------------------------------------------------------------------
// main.cpp
// What it does: runs the program. Sets up the user, shows the menus, logs
// each set, and prints and saves the workout summary.
// How it ties in: this is where every class is used together:
//   User (owns a Goal) -> Workout (owns Exercises) -> Exercise (has Sets).
//
// Flow: main() -> setupUser() -> runMainMenu() -> runWorkoutLoop()
//   -> chooseExercise() + logSets() for each exercise -> printSummary()
// ---------------------------------------------------------------------------
#include "CompoundExercise.h"
#include "Goal.h"
#include "IsolationExercise.h"
#include "User.h"
#include "Workout.h"
#include <fstream>
#include <limits>
#include <map>

using namespace std;

// readNumber(): asks with "prompt" until the user types a number between low
// and high (inclusive), and stores it in "value". Returns false only if input
// ends (e.g. Ctrl-D), so callers can stop cleanly.
// It's a template, so the same code works for int (menu choices, reps, RIR)
// and double (bodyweight, weight lifted). Used by every menu in this file.
// Menu choices are integers, but weights can include a decimal point.
template <typename Number>
bool readNumber(const string& prompt, Number low, Number high, Number& value) {
    while (true) {
        cout << prompt;
        cin >> value;
        // cin.fail(): the user typed something that isn't a number.
        if (cin.fail()) {
            if (cin.eof() || cin.bad()) return false;
            // Clear the error and throw away the rest of the bad line.
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        } else {
            // Reject extra text after the number (e.g. "5 abc") and anything
            // outside the allowed range.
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

// setupUser(): asks for the user's name, bodyweight, and goal, then creates
// the matching Goal subclass and a User that owns it. Returns nullptr if input
// ends. Called once by main(); main() deletes the User at the end.
User* setupUser() {
    string name;
    // Keep asking until the name isn't blank.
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

    // Polymorphism: "goal" is a Goal*, but it points to whichever subclass the
    // user picked. The User now owns it.
    Goal* goal;
    if (choice == 1) goal = new StrengthGoal();
    else if (choice == 2) goal = new HypertrophyGoal();
    else goal = new EnduranceGoal();
    return new User(name, weight, goal);
}

// Temporary choices until ExerciseLibrary can list and create exercises.
// chooseExercise(): asks for a muscle group and an exercise, then creates it
// with "new" as a CompoundExercise or IsolationExercise. Returns it as an
// Exercise* (or nullptr if input ends). Called by runWorkoutLoop(), which
// hands it to Workout::addExercise().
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

// logSets(): logs sets for one exercise until the user says stop.
// For each set: reads reps/weight/RIR, creates a Set, adds it with
// Exercise::addSet(), shows Set::effortTip() and the exercise's
// suggestedRest() for the user's Goal. Shows warmupTip() first.
// Returns false if input ends. Called by runWorkoutLoop().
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
        Set set(reps, weight, rir);
        exercise.addSet(set);
        string effort = set.effortTip();  // empty when RIR is 3 or more
        if (!effort.empty()) cout << effort << '\n';
        // suggestedRest() is virtual: compound and isolation give different times.
        // If it returns 0 or less, fall back to the goal's base rest.
        int seconds = exercise.suggestedRest(goal);
        if (seconds <= 0) seconds = goal.restSeconds();
        cout << "Suggested rest: " << seconds << " seconds.\n";
        if (!readNumber("Another set (1 Yes, 2 No)? ", 1, 2, anotherSet)) return false;
    }
    return true;
}

// Ethan's WorkoutSummary will replace this report.
// printSummary(): writes the full workout report to "out" (cout or a file).
// Prints the user, every set with Goal::judgeSet()'s verdict, total sets,
// total volume (Exercise::totalVolume()), and how many sets each muscle got.
// Called twice by runWorkoutLoop(): once for the screen, once for the file.
void printSummary(ostream& out, const Workout& workout, const User& user) {
    out << "\nWorkout summary\n";
    user.print(out);
    size_t totalSets = 0;
    double volume = 0;
    // map keeps the muscle names sorted alphabetically; each starts at 0.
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
        // Every muscle the exercise works gets credit for all of its sets.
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

// runWorkoutLoop(): runs one workout. Creates a Workout, then repeats
// chooseExercise() + logSets() until the user picks Finish. Then marks the
// workout finished, prints the summary, and appends it to workout_summary.txt.
// Called by runMainMenu(). If input ends partway, it returns early without a
// summary. The Workout (and its exercises) is destroyed when this returns.
void runWorkoutLoop(User& user) {
    Workout workout(&user);
    int anotherExercise = 1;
    while (anotherExercise == 1) {
        Exercise* exercise = chooseExercise();
        if (exercise == nullptr) return;
        // If the Workout didn't take ownership, delete the exercise here so
        // its memory isn't leaked.
        if (!workout.addExercise(exercise)) {
            delete exercise;
            return;
        }
        if (!logSets(*exercise, *user.getGoal())) return;
        if (!readNumber("Another exercise (1 Yes, 2 Finish)? ", 1, 2, anotherExercise)) return;
    }
    workout.finish();
    printSummary(cout, workout, user);
    // ios::app adds to the end of the file instead of overwriting it, so the
    // file keeps a history of every workout.
    ofstream file("workout_summary.txt", ios::app);
    if (file) printSummary(file, workout, user);
    file.close();
    if (file) cout << "Saved to workout_summary.txt\n";
    else cerr << "Could not save to workout_summary.txt\n";
}

// runMainMenu(): repeats "Start workout / Quit" until the user quits or input
// ends. Called by main().
void runMainMenu(User& user) {
    int choice;
    while (readNumber("\nMain menu (1 Start workout, 2 Quit): ", 1, 2, choice)) {
        if (choice == 2) return;
        runWorkoutLoop(user);
    }
}

// main(): the program starts here. Creates the user, shows their info, runs
// the main menu, and deletes the user (and with it, their Goal) at the end.
int main() {
    User* user = setupUser();
    if (user != nullptr) {
        user->print();
        runMainMenu(*user);
        delete user;
    }
    return 0;
}
