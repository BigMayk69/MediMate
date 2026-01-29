# CMake generated Testfile for 
# Source directory: C:/Users/Mayank/Downloads/projects/mediMate/medicore
# Build directory: C:/Users/Mayank/Downloads/projects/mediMate/medicore/build-mingw
# 
# This file includes the relevant testing commands required for 
# testing this directory and lists subdirectories to be tested as well.
add_test(EngineTests "C:/Users/Mayank/Downloads/projects/mediMate/medicore/build-mingw/test_engine.exe")
set_tests_properties(EngineTests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Mayank/Downloads/projects/mediMate/medicore/CMakeLists.txt;76;add_test;C:/Users/Mayank/Downloads/projects/mediMate/medicore/CMakeLists.txt;0;")
add_test(ConflictTests "C:/Users/Mayank/Downloads/projects/mediMate/medicore/build-mingw/test_conflicts.exe")
set_tests_properties(ConflictTests PROPERTIES  _BACKTRACE_TRIPLES "C:/Users/Mayank/Downloads/projects/mediMate/medicore/CMakeLists.txt;80;add_test;C:/Users/Mayank/Downloads/projects/mediMate/medicore/CMakeLists.txt;0;")
subdirs("_deps/json-build")
subdirs("_deps/cpp-httplib-build")
