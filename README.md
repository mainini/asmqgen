# Randomized, Multiple-choice Assembler Exam Question Generator

This is a collection of tools to generate questions for an x86 assembly exam.
It produces a LaTeX-file to be used with
[Auto Multiple Choice (AMC)](https://www.auto-multiple-choice.net/).

Questions can be generated in two ways:

1. Using GCC inline assembly: Questions are effectively executed and the correct
   answer values are taken from the CPU.
2. In free form, i.e. as handwritten questions for AMC.

Generating questions and building exams is mainly done using two Python
scripts:

* [asmqgen.py](asmqgen.py)

  This script compiles [runner.c](runner.c) and includes a specific
  [question](questions/). Questions are defined using a series of C-macros, see
  [example.c](questions/example.c) for an explanation.
  Using parameter `-a`, the question file to include can be specified.

* [examgen.py](examgen.py)

  With this script, multiple questions can be compiled into a single LaTeX-file
  for AMC. It takes as input a CSV file, which specifies which questions to
  include and some additional per-question options. See [exam.csv](exam.csv) for
  a documented example.

*Run the scripts with `-h` to get an explanation of all possible options!*

## Tips for writing questions

* When developing a question, invoke asmqgen.py manually to see what it looks
  like, and to inspect correct and wrong answers.
* Use option `-d` to obtain additional debug output, e.g. the seed used. This
  also works for examgen.py (which then also invokes asmqgen.py with `-d`).
* With option `-k`, the compiled runner is not removed after question
  generation. It can then be run directly, e.g. to inspect it in the debugger.

  Note that the runner itself outputs the assembly code for the question on
  *stderr* and a list of CSV values on *stdout*. The CSV values consist of
  register names and values (first line: input, second line: correct output,
  all other lines: generated wrong answers).
* Running examgen.py with `-n` only generates question content (asmqgen.py and
  free-form questions), but does not embed them into the full
  [AMC template](amc-template.tex).

## Randomization

In addition to the correct answer, asmqgen.py (more precisely: runner.c) may
generate a configurable number of randomized, wrong answers. For the
randomization, a seed may be specified using the `-s` parameter. This can be any
string; it will be hashed using SHA256 to obtain the effective seed value.

*When run with examgen.py, the name of the output file is used as value for
`-s`, hence different output file names generate exams with different seeds!*

## See also

* <https://blog.alex.balgavy.eu/a-practical-guide-to-gcc-inline-assembly/>
* <https://stackoverflow.com/questions/52046512/inline-assembly-force-variable-to-register>
