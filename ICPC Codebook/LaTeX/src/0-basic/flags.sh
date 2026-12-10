-std=c++17 // C++17
-O1 -g // More warnings, debug info
-Wall -Wextra // Common + Extra
-Wshadow // Variable Shadowing
-Wfloat-equal // == on float
-Wlogical-op // Suspicious && / ||
-Wduplicated-cond // Same cond in if-else
-Wfatal-errors // Stop at first error
-D_GLIBCXX_DEBUG // STL bounds / iterators
// Uninit locals become garbage
-ftrivial-auto-var-init=pattern
-fno-sanitize-recover=all // Abort on first error
-fsanitize=address // Memory errors
-fsanitize=undefined // UB
// Float divide by zero / cast overflow
-fsanitize=float-divide-by-zero
-fsanitize=float-cast-overflow
// ASAN_OPTIONS ( Env Variable )
detect_leak=0 // No leak check
detect_stack_use_after_return=1
// Run
ulimit -s unlimited // Deep recursion
timeout 2 // 2s per test
setarch -R // Avoid ASan DEADLYSIGNAL
// Reading the error report
// heap-buffer-overflow   : vector / new array OOB
// stack-buffer-overflow  : local array OOB
// global-buffer-overflow : global array OOB
// stack-use-after-return : pointer to local var
// SEGV on unknown address : null / wild pointer
// runtime error: signed integer overflow
//   ⮕ check long long, __int128 if needed
// runtime error: index out of bounds
//   ⮕ fixed size array OOB ( UBSan bounds )
// runtime error: division by zero
// Error: attempt to subscript container
//   ⮕ STL out of bounds ( _GLIBCXX_DEBUG )
// Error: attempt to dereference a past-the-end
//   iterator ⮕ check it != end() first
// The first "pA.cpp:LINE:COL" in the report is
//   where the bug happened
