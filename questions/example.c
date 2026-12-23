// EXAMPLE QUESTION - DO NOT USE FOR EXAM!

////////////////////////////////////////////////////////////////////////////////
// Define up to four INPUT registers. It is possible to define less registers,
// however order must be kept (e.g. use R_1_IN and R_2_IN in case only two
// registers are required).

// Use rax as the first register, taking default min and max values from
// runner.h.
#define R_1_IN "rax"

// Use rbx as second register, with custom min and max values (inclusive range).
#define R_2_IN "rbx"
#define R_2_IN_MIN -5
#define R_2_IN_MAX 5

// Use rcx as third register, with a list of specific allowed values.
#define R_3_IN "rcx"
#define R_3_IN_VALS {-15, -10, -5, 0, 5, 10, 15}

// Use rdx as fourth register, with its value fixed to 42.
#define R_4_IN "rdx"
#define R_4_IN_VALS {42}

////////////////////////////////////////////////////////////////////////////////
// Define up to four OUTPUT registers, less are possible, but order also has to
// be kept.
// For each output register, NUM_WRONG values will be generated. Configuration
// is similar to the input registers, it is also possible to specify a range
// (with suffixes _MIN and _MAX) or specify a set of values (suffix _VALS).
#define R_1_OUT "r8"

#define R_2_OUT "r9"
#define R_2_OUT_MIN -10
#define R_2_OUT_MAX 10

#define R_3_OUT "r10"
#define R_3_OUT_VALS {-30, -20, -10, 0, 10, 20, 30}

#define R_4_OUT "r11"
#define R_4_OUT_VALS {0, 21, 42, 84, 168}

// Number of wrong answers to generate (default: 4).
// #define NUM_WRONG 4

////////////////////////////////////////////////////////////////////////////////
// Actual assembly code for the question (may include arbitrary mnemonics and
// additional registers). Newlines can be inserted using "\n", and comments
// using "#" (i.e. gas-style comments, they are replaced with nasm comments
// while postprocessing with asmqgen.py!).
#define ASSEMBLY                                                               \
  "shl rax, 1 \n"                                                              \
  "mov r8, rax \n"                                                             \
  "shl rbx, 1 \n"                                                              \
  "mov r9, rbx \n"                                                             \
  "shl rcx, 1 \n"                                                              \
  "mov r10, rcx \n"                                                            \
  "shl rdx, 1 \n"                                                              \
  "# r11 can only be 42 or 84! (example comment) \n"                           \
  "mov r11, rdx \n"
