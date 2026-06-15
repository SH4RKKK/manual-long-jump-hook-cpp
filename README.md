# manual-long-jump-hook-cpp

A small example DLL showing how to install a 64-bit function hook by hand, without a hooking library. It overwrites the start of a target function with a manually written absolute indirect jump, the `FF 25` form that reads its destination from the eight bytes placed right after it, for fourteen bytes total. Execution is routed through a codecave that re-runs the original instructions and jumps back, and the original bytes can be restored to detach.

**Written:** June 2021  
**Language:** C++ (MSVC) and assembly

## Notes

This is a learning example of the hooking technique, not a finished tool.
