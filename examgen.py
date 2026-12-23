#!/usr/bin/env python3
"""Generates multiple questions with asmqgen.py, based on CSV input.

Author: Pascal Mainini <pascal.mainini@bfh.ch>
"""

from argparse import ArgumentParser
from datetime import datetime
from os.path import basename, join, splitext
from subprocess import CalledProcessError, run
from sys import exit, stderr

ASMQGEN = "./asmqgen.py"
DEFAULT_OUTDIR = "./amc-project"
DEFAULT_TITLE = f"Mid-Term Exam {datetime.today().year}"  # noqa: DTZ002 (prevent linter error)

if __name__ == "__main__":
    parser = ArgumentParser()
    parser.add_argument("csv", metavar="CSV", help="CSV file with parameters for all questions")
    parser.add_argument("out", metavar="OUT", nargs="+", help="file(s) to write questions to (also used as per-file seed for asmqen.py!)")
    parser.add_argument("-c", "--compiler", help="compiler used for compiling runner (default: see asmqgen.py)")
    parser.add_argument("-d", "--debug", action="store_true", help="print debug information (also for asmqgen.py)")
    parser.add_argument("-n", "--no-amc", action="store_true", help="generate questions only, skip AMC processing")
    parser.add_argument("-o", "--outdir", default=DEFAULT_OUTDIR, help=f'directory for writing output files (default: "{DEFAULT_OUTDIR}")')
    parser.add_argument("-t", "--title", default=DEFAULT_TITLE, help=f'title of the exam (default: "{DEFAULT_TITLE}")')
    args = parser.parse_args()

    if args.no_amc:
        print("Skipping Auto Multiple Choice processing!")
    else:
        from jinja2 import Environment, FileSystemLoader, TemplateNotFound

        env = Environment(loader=FileSystemLoader("."), block_start_string="[%", block_end_string="%]", variable_start_string="[=", variable_end_string="=]", autoescape=True)
        try:
            template = env.get_template("amc-template.tex")
        except TemplateNotFound:
            print("Error! Script must be run in same directory as amc-template.tex!", file=stderr)
            exit(1)

    with open(args.csv) as csv:
        lines = 0
        invocations = []
        for line in csv:
            lines += 1
            if line.startswith("#"):
                continue

            invocation = line.strip().split(",")
            if invocation[0] == "":
                print(f'Error! Missing input file on line {lines} of "{args.csv}" or malformed line!', file=stderr)
                exit(2)

            if invocation[1] == "":
                invocation[1] = "1"

            invocations.append(invocation)

    for out in args.out:
        outname = out + ".tex" if not out.endswith(".tex") else out
        outpath = join(args.outdir, outname)
        with open(outpath, "w") as outfile:
            print(f'Writing to file "{outpath}"...')

            elements = []
            questions = ""
            for [asm, variants, element, question, bareme] in invocations:
                if asm.endswith(".tex"):
                    if element == "":
                        elements.append(splitext(basename(asm))[0])
                    else:
                        elements.append(element)

                    print(f'Including file: "{asm}"')
                    with open(asm) as infile:
                        questions += infile.read()
                else:
                    # note: variant range and basename code duplicated from asmqgen.py!
                    for variant in range(1, int(variants) + 1):
                        if element == "":
                            elements.append(f"{splitext(basename(asm))[0]}{variant}")
                        else:
                            elements.append(f"{element}{variant}")

                    cmd = [ASMQGEN, "-s", outname, "-a", asm]
                    cmd += ["-e", element] if element else []
                    cmd += ["-q", question] if question else []
                    cmd += ["-b", bareme] if bareme else []
                    cmd += ["-c", args.compiler] if args.compiler is not None else []
                    cmd += ["-d"] if args.debug else []
                    cmd.append(variants)

                    print(f'Including generated question: "{" ".join(cmd)}"')
                    try:
                        proc = run(cmd, capture_output=True, check=True)
                        questions += proc.stdout.decode()
                        if args.debug:
                            print(proc.stderr.decode(), file=stderr)
                    except CalledProcessError as e:
                        print(f"Error executing runner!\n{e.stdout.decode()}{e.stderr.decode()}", file=stderr)
                        exit(3)

            if args.no_amc:
                outfile.write(questions)
            else:
                context = {"questions": questions, "title": args.title, "elements": elements}
                if args.debug:
                    print(f"Context: {context}", file=stderr)
                outfile.write(template.render(context))
