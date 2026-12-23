// Expect:
// * Identical input and output for rax, rbx, rcx, rdx
// * 4 Wrong output values
// * Input and output values between 0 and 9 (inclusive)

// Input registers
#define R_1_IN "rax"
#define R_1_IN_VALS {-1, 1}
#define R_2_IN "rbx"
#define R_2_IN_VALS {-15, -10, -5, 0, 5, 10, 15}
#define R_3_IN "rcx"
#define R_3_IN_VALS {-15, -10, -5, 0, 5, 10, 15}
#define R_4_IN "rdx"
#define R_4_IN_VALS {-15, -10, -5, 0, 5, 10, 15}

// Output registers
#define R_1_OUT "rax"
#define R_1_OUT_VALS {-15, -10, -5, 0, 5, 10, 15}
#define R_2_OUT "rbx"
#define R_2_OUT_VALS {-15, -10, -5, 0, 5, 10, 15}
#define R_3_OUT "rcx"
#define R_3_OUT_VALS {-15, -10, -5, 0, 5, 10, 15}
#define R_4_OUT "rdx"
#define R_4_OUT_VALS {-15, -10, -5, 0, 5, 10, 15}

// Number of wrong answers
// #define NUM_WRONG 4

// Actual assembly code
#define ASSEMBLY "nop \n"
