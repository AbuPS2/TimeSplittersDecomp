# Not matched yet

One line per function that stays assembly after honest tries.

- util/rnd.c newrnd2: the body matches but the program holds the seed address in a register with addiu from the global pointer, and the compiler folds it into ld 0(gp). Tried a pointer, a one word array, an extern, a struct in sdata, volatile, other flags.
