# The tooling of inihRustBee

- `reference/`: what the hive's judge reads of this project: `project.json` (the units, their bounds, the image the
  judge uses), `build-reference` (the reference's driver and the generator of cases), `build-unit` (one unit's
  driver; it also holds the project's rule on what a unit's file may hold: `port/LEAVES.md`). The judge is the
  hive's (`docs/reference-judge.md` of Bee-ruche/hive): it runs these scripts in containers without network.
- `check.sh`: the quick check of one unit, for who writes it: the same scripts, on cases drawn now.
- `sandbox/`: where project code runs on your machine, and nowhere else.
- `judge/`: a known failure (a unit the judge must refuse) and the reason it is refused for; the project's check of
  its judge (`.github/workflows/judge-check.yml`) uses them.

## Sandbox

Two forms, the same as for every project of the hive:

- **The image** (`sandbox/Dockerfile`): the system and the compilers the judge uses for this project. Build it
  (with network; it holds nothing of the project), then run the check in it, without network, the clone mounted
  read-only:
  `docker build -t bee-inih bee/sandbox` then `bee/sandbox/docker.sh sh bee/check.sh rstrip`.
  A worker through the hive's local launcher runs none of these by hand: `local.sh sandbox` builds the image itself,
  from the project's commit.
- **Without Docker** (`sandbox/sans-docker.sh <command>`, Linux): no network, none of your environment, an empty
  home; the work tree is the one writable place, but for its guarded paths, read-only there. A unit,
  `port/src/<unit>.rs`, is the command's to write. After a run, treat what stays writable as untrusted.

The check writes in the sandbox's own `/tmp` only.
