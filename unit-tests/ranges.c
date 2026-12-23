// Expect:
// * Identical input and output for rax, rbx, rcx, rdx
// * Input: rax 0..5, rbx -5..5, rcx 0..100, rdx -100..100
// * Output: rax 0..5, rbx -5..5, rcx 0..100, rdx -100..100
// * 4 Wrong output values

// Input registers
#define R_1_IN "rax"
#define R_1_IN_MIN 0
#define R_1_IN_MAX 5
#define R_2_IN "rbx"
#define R_2_IN_MIN -5
#define R_2_IN_MAX 5
#define R_3_IN "rcx"
#define R_3_IN_MIN 0
#define R_3_IN_MAX 100
#define R_4_IN "rdx"
#define R_4_IN_MIN -100
#define R_4_IN_MAX 100

// Output registers
#define R_1_OUT "rax"
#define R_1_OUT_MIN 0
#define R_1_OUT_MAX 5
#define R_2_OUT "rbx"
#define R_2_OUT_MIN -5
#define R_2_OUT_MAX 5
#define R_3_OUT "rcx"
#define R_3_OUT_MIN 0
#define R_3_OUT_MAX 100
#define R_4_OUT "rdx"
#define R_4_OUT_MIN -100
#define R_4_OUT_MAX 100

// Number of wrong answers
// #define NUM_WRONG 4

// Actual assembly code
#define ASSEMBLY "nop \n"
