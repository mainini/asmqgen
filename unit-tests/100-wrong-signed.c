// Expect:
// * Identical input and output for rax, rbx, rcx, rdx
// * 100 Wrong output values
// * Input values between 0 and 9 (inclusive)
// * Output values between -50 and 51 (inclusive)

// Input registers
#define R_1_IN "rax"
#define R_2_IN "rbx"
#define R_3_IN "rcx"
#define R_4_IN "rdx"

// Output registers
#define R_1_OUT "rax"
#define R_1_OUT_MIN -50
#define R_1_OUT_MAX 51
#define R_2_OUT "rbx"
#define R_2_OUT_MIN -50
#define R_2_OUT_MAX 51
#define R_3_OUT "rcx"
#define R_3_OUT_MIN -50
#define R_3_OUT_MAX 51
#define R_4_OUT "rdx"
#define R_4_OUT_MIN -50
#define R_4_OUT_MAX 51

// Number of wrong answers
#define NUM_WRONG 100

// Actual assembly code
#define ASSEMBLY "nop \n"
