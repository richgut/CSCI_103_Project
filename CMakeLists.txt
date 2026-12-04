cmake_minimum_required(VERSION 3.20)
project(CSCI_103_Project)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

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

target_compile_options(CSCI_103_Project PRIVATE -Wall -Wextra)
