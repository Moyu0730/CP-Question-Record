-std=c++17 // C++17
-O2 -g // Debug info, line numbers in reports
-Wall -Wextra // Common + Extra warnings
-Wshadow // Variable Shadowing
-D_GLIBCXX_DEBUG // STL bounds / iterators
-fsanitize=address // Memory errors
-fsanitize=undefined // UB
// Run
ulimit -s unlimited // Deep recursion
timeout 2 // 2s per test
setarch -R // Avoid ASan DEADLYSIGNAL
// Reading the error report
// heap-buffer-overflow: vector / new array OOB
// stack-buffer-overflow: local array OOB
// global-buffer-overflow: global array OOB
// stack-use-after-return: pointer to local var
// SEGV on unknown address: null / wild pointer
// runtime error: signed integer overflow
//   ⮕ check long long, __int128 if needed
// runtime error: index out of bounds
//   ⮕ fixed size array OOB (UBSan bounds)
// runtime error: division by zero
// Error: attempt to subscript container
//   ⮕ STL out of bounds (_GLIBCXX_DEBUG)
// Error: attempt to dereference a past-the-end
//   iterator ⮕ check it != end() first
// The first "pA.cpp:LINE:COL" in the report is
//   where the bug happened
