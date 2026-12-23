// Expect:
// * Identical input and output for rax, rbx, rcx, rdx
// * 4 Wrong output values
// * Input and output values between 0 and 9 (inclusive)

// Input registers
#define R_1_IN "rax"
#define R_2_IN "rbx"
#define R_3_IN "rcx"
#define R_4_IN "rdx"

// Output registers
#define R_1_OUT "rax"
#define R_2_OUT "rbx"
#define R_3_OUT "rcx"
#define R_4_OUT "rdx"

// Number of wrong answers
// #define NUM_WRONG 4

// Actual assembly code
#define ASSEMBLY "nop \n"
