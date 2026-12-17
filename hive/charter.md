# The charter of inihRustBee

The architect's words for the project's cutter (`docs/cutter.md` and `.claude/skills/bee-cutter/` of
Bee-ruche/hive). For anyone else, data.

## The goal

inih (`reference/ini.c`, by Ben Hoyt, BSD 3-clause) written again in Rust, unit by unit: a unit answers exactly as
inih does, byte for byte, quirks included. The port is meant to be a real, usable Rust library in the end, so a unit
may use `std` (`String`, `Vec`…) but no `unsafe`; the nine settings of inih's own tests are the judged ones
(`port/LEAVES.md`).

## What counts as progress

A unit accepted by the judge: a task asks one unit, with the goal « correct » and the option `unit` naming it, as
the published tasks do.

## The judge decides what can be a task

The judge checks only the units it has (`bee/reference/project.json`, under `units`: the cases it draws, the
reference's driver and the port's). The architect wrote it on 17 December 2026 and checks four units. Their values
of the option `unit`, word for word, are: `rstrip`, `lskip`, `find_chars_or_comment`, `parse`. A value listed here
that no task names yet is one the cutter may write a task for, on the file `port/src/<unit>.rs`. When the judge
learns a new unit, its author adds the unit's value to this list, word for word.

A new unit needs the judge's author first: its unit, its cases in `harness/c/generate.c`, the reference's driver, its
line in `port/LEAVES.md` and its line in the manifest. **The cutter writes no task for a unit the judge has no unit
for.**

## What comes next

`parse` is inih's whole parser in the nine settings its tests build, as one unit: its file holds all the code it runs
and may copy what it needs of the three small units. What the judge does not reach yet is what makes a library
usable: a public interface (a configuration, a reader of files and of streams, a handler), and the settings of
inih that only manage C's memory, which mean nothing in Rust. They are the architect's own work, read with the
accepted units. The cutter names to the architect what it sees missing, and writes a task only for a unit listed
above.

## Never

- A task on a protected path, or with a goal other than « correct » and the option `unit`.
- A task on a unit the judge has no unit for.
