#!/usr/bin/env python3
"""Measure the completeness of the SDK for each release of Mac OS X.

    completeness.py [--clang clang] [--update]

For each release and each architecture in exports/, the script runs
tools/parity.py and reads the "All" row of its table. The completeness
is the number of public exported names that the headers declare,
divided by the number of public exported names. The names are the C
functions, the variables and the Objective-C classes that the libraries
of the system export, without the private names (see docs/parity.md).

The script prints a table with one row for each release and
architecture, one row for each release and one row for all releases.
With --update, it writes the table into docs/completeness.md and the
total into README.md.

Refer to docs/completeness.md.
"""

import argparse
import os
import re
import subprocess
import sys

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RELEASES = ["10.0", "10.1", "10.2", "10.3", "10.4", "10.5", "10.6", "10.7", "10.8", "10.9", "10.10", "10.11", "10.12", "10.13", "10.14", "10.15"]


def arches(release):
    """Return the architectures that have an export file for RELEASE."""
    d = os.path.join(HERE, "exports", release)
    return sorted(f[:-len(".exports")] for f in os.listdir(d) if f.endswith(".exports"))


def measure(clang, release, arch):
    """Run parity.py for RELEASE and ARCH and return (public, declared)."""
    out = subprocess.run([sys.executable, os.path.join(HERE, "tools", "parity.py"),
                          "--clang", clang, "--release", release, "--arch", arch],
                         capture_output=True, text=True, check=True).stdout
    for line in out.splitlines():
        if line.startswith("| **All** |"):
            cells = [c.strip() for c in line.strip("|").split("|")]
            total, have, priv = int(cells[2]), int(cells[3]), int(cells[5])
            return total - priv, have
    raise SystemExit("parity.py gave no total for %s %s" % (release, arch))


def pct(have, total):
    """Return HAVE of TOTAL as a whole percentage, rounded down."""
    return 100 * have // total if total else 0


def replace(path, start, end, text):
    """Replace the text between the markers START and END in the file PATH."""
    with open(path) as f:
        doc = f.read()
    a, b = doc.index(start) + len(start), doc.index(end)
    with open(path, "w") as f:
        f.write(doc[:a] + text + doc[b:])


def main():
    """Measure each release, print the table and optionally update the files."""
    ap = argparse.ArgumentParser()
    ap.add_argument("--clang", default=os.environ.get("CLANG", "clang"))
    ap.add_argument("--update", action="store_true",
                    help="write the table into docs/completeness.md and the total into README.md")
    args = ap.parse_args()

    lines = ["| Release | Architecture | Public names | Declared | Completeness |",
             "| --- | --- | ---: | ---: | ---: |"]
    all_total = all_have = 0
    for release in RELEASES:
        rel_total = rel_have = 0
        for arch in arches(release):
            total, have = measure(args.clang, release, arch)
            lines.append("| %s | %s | %d | %d | %d%% |" % (release, arch, total, have, pct(have, total)))
            rel_total += total
            rel_have += have
        lines.append("| **%s** | all | %d | %d | **%d%%** |"
                     % (release, rel_total, rel_have, pct(rel_have, rel_total)))
        all_total += rel_total
        all_have += rel_have
    lines.append("| **All** | all | %d | %d | **%d%%** |"
                 % (all_total, all_have, pct(all_have, all_total)))
    text = "\n".join(lines) + "\n"
    sys.stdout.write(text)
    if args.update:
        replace(os.path.join(HERE, "docs", "completeness.md"),
                "<!-- completeness table start -->\n", "<!-- completeness table end -->", text)
        with open(os.path.join(HERE, "README.md")) as f:
            readme = f.read()
        readme = re.sub(r"Completeness: \d+%", "Completeness: %d%%" % pct(all_have, all_total), readme)
        with open(os.path.join(HERE, "README.md"), "w") as f:
            f.write(readme)


if __name__ == "__main__":
    main()
