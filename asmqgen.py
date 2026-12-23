#!/usr/bin/env python3
"""Simple generator for randomized, multiple-choice assembler exam questions.

Author: Pascal Mainini <pascal.mainini@bfh.ch>
"""

from argparse import ArgumentParser
from contextlib import suppress
from hashlib import sha256
from os import remove
from os.path import basename, isfile, splitext
from random import randint, seed
from subprocess import CalledProcessError, run
from sys import exit, stderr

DEFAULT_ASM = "questions/example.c"
DEFAULT_BAREME = "m=0,b=1"
DEFAULT_COMPILER = "/usr/bin/gcc"
DEFAULT_SEED = ""


def _cleanup(keep, retval):
    if not keep:
        with suppress(FileNotFoundError):
            remove("./runner")
    exit(retval)


def _format_response(reg_csv):
    vals = [x for x in reg_csv.split(",") if x]
    response = ""

    for i in range(0, len(vals), 2):
        response += f"{vals[i]} = {vals[i+1]}, "

    return response[:-2]


if __name__ == "__main__":
    parser = ArgumentParser()
    parser.add_argument("variants", metavar="VARIANTS", type=int, help="number of variants to generate")
    parser.add_argument("-a", "--asm", default=DEFAULT_ASM, help=f'assembler source file to use (default: "{DEFAULT_ASM}")')
    parser.add_argument("-b", "--bareme", default=DEFAULT_BAREME, help=f'value for \\bareme (default: "{DEFAULT_BAREME}")')
    parser.add_argument("-c", "--compiler", default=DEFAULT_COMPILER, help=f'compiler used for compiling runner (default: "{DEFAULT_COMPILER}")')
    parser.add_argument("-d", "--debug", action="store_true", help="print debug information")
    parser.add_argument("-e", "--element", help="value for \\element (default: name of assembler source file without extension)")
    parser.add_argument("-k", "--keep", action="store_true", help="do not remove compiled runner")
    parser.add_argument("-q", "--question", help="value for \\question (default: same as --element)")
    parser.add_argument("-s", "--seed", default=DEFAULT_SEED, help=f'random seed (default: "{DEFAULT_SEED}")')
    args = parser.parse_args()

    if args.element is None:
        args.element = splitext(basename(args.asm))[0]
    if args.question is None:
        args.question = args.element
    if args.debug:
        print(f"ASM: {args.asm}\nElement: {args.element}\nQuestion: {args.question}", file=stderr)

    if not isfile("./runner.c"):
        print("Error! Script must be run in same directory as runner.c!", file=stderr)
        _cleanup(args.keep, 1)

    if args.debug:
        print("Compiling runner...", file=stderr)
    try:
        proc = run([args.compiler, "-Wall", "-Wextra", "-Werror", "-Wno-unused-variable", "-O0", "-masm=intel", "--include", args.asm, "-o", "runner", "runner.c"], check=True)
    except CalledProcessError:
        print("Error while compiling!", file=stderr)
        _cleanup(args.keep, 2)

    seedval = int(sha256(args.seed.encode()).hexdigest(), 16)
    if args.debug:
        print(f"Seed: {seedval}", file=stderr)
    seed(seedval)

    for variant in range(1, args.variants + 1):
        runner = ["./runner", str(randint(1, 10000)) + str(variant)]
        if args.debug:
            print(" ".join(runner), file=stderr)
        try:
            proc = run(runner, capture_output=True, check=True)
        except CalledProcessError as e:
            print(f"Error executing runner!\n{e.stdout.decode()}{e.stderr.decode()}", file=stderr)
            _cleanup(args.keep, 3)

        # runner returns register values (input, output and generated wrong outputs) as CSV on stdout.
        # The compiled assembly code is returned on stderr.
        # Note: for both, we remove trailing \n with [:-1]
        reg_csv = proc.stdout.decode().split("\n")[:-1]
        asm = proc.stderr.decode()[:-1]

        if args.debug:
            print("Registers:", file=stderr)
            print("\n".join(reg_csv), file=stderr)
            print(f"Assembly:\n{asm}", file=stderr)

        # The first line of reg_csv contains the input values and is not used further, as it is also given as comment in asm.
        # The second line then contains the correct output and all subsequent lines the wrong ones.
        correct = reg_csv[1]
        wrong = reg_csv[2:]

        print(f"\\element{{{args.element}{variant}}}{{\n\\begin{{question}}{{{args.question}{variant}}}\n\\bareme{{{args.bareme}}}")
        print("\\begin{lstlisting}^^J")
        print(asm.replace("\n", "^^J\n").replace("#", ";"))
        print("\\end{lstlisting}")
        print("\\begin{reponseshoriz}")
        print(f"  \\bonne{{{_format_response(correct)}}}")
        for w in wrong:
            print(f"  \\mauvaise{{{_format_response(w)}}}")
        print("\\end{reponseshoriz}\n\\end{question}\n}\n")

    _cleanup(args.keep, 0)
