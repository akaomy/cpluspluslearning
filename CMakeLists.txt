cmake_minimum_required(VERSION 3.30)
project(cpluspluslearning)

set(CMAKE_CXX_STANDARD 14)

include_directories("2 IntermSoftwDesign/Assgnmnt5")

add_executable(cpluspluslearning
    "2 IntermSoftwDesign/Assgnmnt5/DatasetContainer.cpp"
    "2 IntermSoftwDesign/Assgnmnt5/DatasetContainer.h"
    "2 IntermSoftwDesign/Assgnmnt5/main.cpp"
    "2 IntermSoftwDesign/Assgnmnt5/output_test.txt"
    "2 IntermSoftwDesign/Assgnmnt5/README.md")
