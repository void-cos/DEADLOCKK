# CMake generated Testfile for 
# Source directory: C:/Users/Rodina Ibrahim/Desktop/DEADLOCK
# Build directory: C:/Users/Rodina Ibrahim/Desktop/DEADLOCK/build
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(deadlock_tests "C:/Users/Rodina Ibrahim/Desktop/DEADLOCK/build/deadlock_tests.exe")
set_tests_properties(deadlock_tests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Rodina Ibrahim/Desktop/DEADLOCK/CMakeLists.txt;87;add_test;C:/Users/Rodina Ibrahim/Desktop/DEADLOCK/CMakeLists.txt;0;")
subdirs("external/SDL")
