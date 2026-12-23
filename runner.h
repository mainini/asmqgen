////////////////////////////////////////////////////////////////////////////////
// Default params for INPUT registers.

#if !defined(R_1_IN_MIN)
#define R_1_IN_MIN 0
#endif

#if !defined(R_1_IN_MAX)
#define R_1_IN_MAX 9
#endif

#if !defined(R_2_IN_MIN)
#define R_2_IN_MIN 0
#endif

#if !defined(R_2_IN_MAX)
#define R_2_IN_MAX 9
#endif

#if !defined(R_3_IN_MIN)
#define R_3_IN_MIN 0
#endif

#if !defined(R_3_IN_MAX)
#define R_3_IN_MAX 9
#endif

#if !defined(R_4_IN_MIN)
#define R_4_IN_MIN 0
#endif

#if !defined(R_4_IN_MAX)
#define R_4_IN_MAX 9
#endif

////////////////////////////////////////////////////////////////////////////////
// Default params for OUTPUT registers.

#if !defined(NUM_WRONG)
#define NUM_WRONG 4
#endif

#if !defined(R_1_OUT_MIN)
#define R_1_OUT_MIN 0
#endif

#if !defined(R_1_OUT_MAX)
#define R_1_OUT_MAX 9
#endif

#if !defined(R_2_OUT_MIN)
#define R_2_OUT_MIN 0
#endif

#if !defined(R_2_OUT_MAX)
#define R_2_OUT_MAX 9
#endif

#if !defined(R_3_OUT_MIN)
#define R_3_OUT_MIN 0
#endif

#if !defined(R_3_OUT_MAX)
#define R_3_OUT_MAX 9
#endif

#if !defined(R_4_OUT_MIN)
#define R_4_OUT_MIN 0
#endif

#if !defined(R_4_OUT_MAX)
#define R_4_OUT_MAX 9
#endif

////////////////////////////////////////////////////////////////////////////////
// Default ASSEMBLY code to allow compilation without external include.

#if !defined(ASSEMBLY)
#define ASSEMBLY "nop ;"
#endif

////////////////////////////////////////////////////////////////////////////////
// Macro functions.

#define generate_in_rand(REG, VAR, STDERR)                                     \
  int64_t VAR = (rand() % ((REG##_MAX) - (REG##_MIN) + 1)) + (REG##_MIN);      \
  printf(REG ",%ld,", VAR);                                                    \
  if ((STDERR))                                                                \
    fprintf(stderr, "; " REG " = %ld", VAR);

#define generate_in_vals(REG, VAR, STDERR)                                     \
  int64_t VAR;                                                                 \
  {                                                                            \
    int64_t vals[] = REG##_VALS;                                               \
    VAR = vals[rand() % (sizeof(vals) / sizeof(int64_t))];                     \
  }                                                                            \
  printf(REG ",%ld,", VAR);                                                    \
  if ((STDERR))                                                                \
    fprintf(stderr, "; " REG " = %ld", VAR);
