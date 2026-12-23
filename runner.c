/*
 * A crude way of running assembly snippets with randomized register input.
 * Compile using CFLAGS="-Wall -Wextra -Wno-unused-variable -O0 -masm=intel" and
 * specify which question to run using "--include".
 *
 * Example:
 * gcc -Wall -Wextra -Wno-unused-variable -O0 -masm=intel -o runner runner.c \
 *     --include questions/example.c
 */
#include "runner.h"
#include <inttypes.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int64_t generate_out_rand(char *reg, int64_t *values, int64_t min,
                          int64_t max) {
  if (imaxabs(max - min) < NUM_WRONG + 1) {
    fflush(stdout);
    fprintf(stderr,
            "\nError! Range (MIN-MAX) too small for register %s (need: %d)!\n",
            reg, NUM_WRONG + 1);
    exit(1);
  }

  int64_t value;
  bool unique;

  do {
    unique = true;
    value = (rand() % (max - min + 1)) + min;

    for (size_t i = 0; i < NUM_WRONG + 1; i++) {
      if (values[i] == value) {
        unique = false;
        break;
      }
    }
  } while (!unique);

  printf("%s,%ld,", reg, value);
  return value;
}

int64_t generate_out_vals(char *reg, int64_t *out_vals, int64_t *given_vals,
                          size_t n_given_vals) {
  if (n_given_vals < NUM_WRONG + 1) {
    fflush(stdout);
    fprintf(stderr,
            "\nError! Not enough OUT_VALS for register %s (need: %d)!\n", reg,
            NUM_WRONG + 1);
    exit(1);
  }

  int64_t value;
  bool unique;

  do {
    unique = true;
    value = given_vals[rand() % n_given_vals];

    for (size_t i = 0; i < NUM_WRONG + 1; i++) {
      if (out_vals[i] == value) {
        unique = false;
        break;
      }
    }
  } while (!unique);

  printf("%s,%ld,", reg, value);
  return value;
}

int main(int argc, char *argv[]) {
  if (argc != 2) {
    printf("Usage: %s <RANDOM_SEED>\n", argv[0]);
    return 1;
  }

  // ...yes, we ignore atoi()-errors...
  srand(atoi(argv[1]));

  // Generate input registers values, either with random numbers in a given
  // range or with values randomly chosen out of a list.
  fprintf(stderr, "; Initial values:\n");
#if defined(R_1_IN) && defined(R_1_IN_VALS)
  generate_in_vals(R_1_IN, r1_in, true);
#elif defined(R_1_IN)
  generate_in_rand(R_1_IN, r1_in, true);
#endif
#if defined(R_2_IN) && defined(R_2_IN_VALS)
  generate_in_vals(R_2_IN, r2_in, true);
#elif defined(R_2_IN)
  generate_in_rand(R_2_IN, r2_in, true);
#endif
#if defined(R_3_IN) && defined(R_3_IN_VALS)
  generate_in_vals(R_3_IN, r3_in, true);
#elif defined(R_3_IN)
  generate_in_rand(R_3_IN, r3_in, true);
#endif
#if defined(R_4_IN) && defined(R_4_IN_VALS)
  generate_in_vals(R_4_IN, r4_in, true);
#elif defined(R_4_IN)
  generate_in_rand(R_4_IN, r4_in, true);
#endif
  putchar('\n');
  fprintf(stderr, "\n\n");

  //////////////////////////////////////////////////////////////////////////////

  // Initialize input registers with the values generated above.
  // ATTENTION: Must be done as last step before inline assembly!
#if defined(R_1_IN)
  register int64_t tmp1 asm(R_1_IN) = r1_in;
#endif
#if defined(R_2_IN)
  register int64_t tmp2 asm(R_2_IN) = r2_in;
#endif
#if defined(R_3_IN)
  register int64_t tmp3 asm(R_3_IN) = r3_in;
#endif
#if defined(R_4_IN)
  register int64_t tmp4 asm(R_4_IN) = r4_in;
#endif

  // Execute effective assembly code
  asm volatile(ASSEMBLY);

  // Read back defined output registers. As the asm()-keyword binds the
  // variables to the registers, we immediately copy them to "normal" variables
  // in order to avoid later side effects.
  // ATTENTION: Must be done right after executing the assembly code!
#if defined(R_4_OUT)
  register int64_t tmp5 asm(R_1_OUT);
  int64_t r1_out = tmp5;
  register int64_t tmp6 asm(R_2_OUT);
  int64_t r2_out = tmp6;
  register int64_t tmp7 asm(R_3_OUT);
  int64_t r3_out = tmp7;
  register int64_t tmp8 asm(R_4_OUT);
  int64_t r4_out = tmp8;
  printf(R_1_OUT ",%ld," R_2_OUT ",%ld," R_3_OUT ",%ld," R_4_OUT ",%ld,",
         r1_out, r2_out, r3_out, r4_out);
#elif defined(R_3_OUT)
  register int64_t tmp5 asm(R_1_OUT);
  int64_t r1_out = tmp5;
  register int64_t tmp6 asm(R_2_OUT);
  int64_t r2_out = tmp6;
  register int64_t tmp7 asm(R_3_OUT);
  int64_t r3_out = tmp7;
  printf(R_1_OUT ",%ld," R_2_OUT ",%ld," R_3_OUT ",%ld,", r1_out, r2_out,
         r3_out);
#elif defined(R_2_OUT)
  register int64_t tmp5 asm(R_1_OUT);
  int64_t r1_out = tmp5;
  register int64_t tmp6 asm(R_2_OUT);
  int64_t r2_out = tmp6;
  printf(R_1_OUT ",%ld," R_2_OUT ",%ld,", r1_out, r2_out);
#elif defined(R_1_OUT)
  register int64_t tmp5 asm(R_1_OUT);
  int64_t r1_out = tmp5;
  printf(R_1_OUT ",%ld,", r1_out);
#endif

  // For each defined output register an array is created, which holds the
  // correct and wrong values. This is required for eliminating duplicate values
  // in the generate_out_* functions.
#if defined(R_1_OUT)
  int64_t r1_out_vals[NUM_WRONG + 1];
  r1_out_vals[0] = r1_out;
#endif
#if defined(R_2_OUT)
  int64_t r2_out_vals[NUM_WRONG + 1];
  r2_out_vals[0] = r2_out;
#endif
#if defined(R_3_OUT)
  int64_t r3_out_vals[NUM_WRONG + 1];
  r3_out_vals[0] = r3_out;
#endif
#if defined(R_4_OUT)
  int64_t r4_out_vals[NUM_WRONG + 1];
  r4_out_vals[0] = r4_out;
#endif

  // Generate the desired number of wrong values.
  putchar('\n');
  for (size_t i = 1; i < NUM_WRONG + 1; i++) {
#if defined(R_1_OUT) && defined(R_1_OUT_VALS)
    int64_t r1_given_vals[] = R_1_OUT_VALS;
    r1_out_vals[i] = generate_out_vals(R_1_OUT, r1_out_vals, r1_given_vals,
                                       sizeof(r1_given_vals) / sizeof(int64_t));
#elif defined(R_1_OUT)
    r1_out_vals[i] =
        generate_out_rand(R_1_OUT, r1_out_vals, R_1_OUT_MIN, R_1_OUT_MAX);
#endif
#if defined(R_2_OUT) && defined(R_2_OUT_VALS)
    int64_t r2_given_vals[] = R_2_OUT_VALS;
    r2_out_vals[i] = generate_out_vals(R_2_OUT, r2_out_vals, r2_given_vals,
                                       sizeof(r2_given_vals) / sizeof(int64_t));
#elif defined(R_2_OUT)
    r2_out_vals[i] =
        generate_out_rand(R_2_OUT, r2_out_vals, R_2_OUT_MIN, R_2_OUT_MAX);
#endif
#if defined(R_3_OUT) && defined(R_3_OUT_VALS)
    int64_t r3_given_vals[] = R_3_OUT_VALS;
    r3_out_vals[i] = generate_out_vals(R_3_OUT, r3_out_vals, r3_given_vals,
                                       sizeof(r3_given_vals) / sizeof(int64_t));
#elif defined(R_3_OUT)
    r3_out_vals[i] =
        generate_out_rand(R_3_OUT, r3_out_vals, R_3_OUT_MIN, R_3_OUT_MAX);
#endif
#if defined(R_4_OUT) && defined(R_4_OUT_VALS)
    int64_t r4_given_vals[] = R_4_OUT_VALS;
    r4_out_vals[i] = generate_out_vals(R_4_OUT, r4_out_vals, r4_given_vals,
                                       sizeof(r4_given_vals) / sizeof(int64_t));
#elif defined(R_4_OUT)
    r4_out_vals[i] =
        generate_out_rand(R_4_OUT, r4_out_vals, R_4_OUT_MIN, R_4_OUT_MAX);
#endif
    putchar('\n');
  }

  //////////////////////////////////////////////////////////////////////////////

  // Replace ';' with '\n' and print the executed assembly code
  char assembly[] = ASSEMBLY;
  char *p;
  while ((p = strchr(assembly, ';')) != NULL)
    *p++ = '\n';
  fprintf(stderr, "%s", assembly);
}
