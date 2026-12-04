# -----------------------------------------------------------------------------
# CMakeLists.txt: tells CMake (and CLion) how to build the program.
# Every .cpp file in the project must be listed in add_executable() below,
# or the build fails with "undefined symbols" errors.
# -----------------------------------------------------------------------------
cmake_minimum_required(VERSION 3.20)
project(CSCI_103_Project)

# Compile as C++20, and fail if the compiler doesn't support it.
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Builds one program, CSCI_103_Project, from these source files.
# Header (.h) files don't go here; they're pulled in by #include.
add_executable(CSCI_103_Project
        main.cpp
        Set.cpp
        Exercise.cpp
        CompoundExercise.cpp
        IsolationExercise.cpp
        Goal.cpp
        User.cpp
        Workout.cpp
        ExerciseLibrary.cpp
        WorkoutSummary.cpp
)

# Turn on extra compiler warnings so CLion flags likely mistakes.
target_compile_options(CSCI_103_Project PRIVATE -Wall -Wextra)
