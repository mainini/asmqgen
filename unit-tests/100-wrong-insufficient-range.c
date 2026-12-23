// Expect: runner should abort as default ranges are too small for required
// number of wrong answers!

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
#define NUM_WRONG 100

// Actual assembly code
#define ASSEMBLY "nop \n"
