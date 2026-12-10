# Contributing guide

Short rules so everyone's work fits together. Keep it simple.

## 1. Golden rules
1. Never commit directly to `main`.
2. Every change goes through a Pull Request (PR) approved by someone else.
3. Never commit passwords. `secrets.h` and `.env` stay local.
4. Keep `main` building. If your code breaks the build, do not merge.

## 2. Branches
Create one branch per task, named `<area>-<short-description>` in lowercase with dashes:

| Area | Example |
|---|---|
| firmware | `firmware-buzzer`, `firmware-mqtt-reconnect` |
| dashboard | `dashboard-live-graph` |
| hardware | `hardware-fan-circuit` |
| docs | `docs-test-plan` |
| fix | `fix-smoke-threshold` |

Always start from an up-to-date `main`:

    git checkout main
    git pull
    git checkout -b firmware-buzzer

Keep branches short-lived (a few days). Delete them after merging.

## 3. Commits
Small, frequent commits with a clear message in the present tense, starting with a prefix:

| Prefix | Use for | Example |
|---|---|---|
| `feat:` | new functionality | `feat: add buzzer alarm on threshold` |
| `fix:` | bug fix | `fix: debounce mode button` |
| `docs:` | documentation | `docs: update pinout table` |
| `test:` | sensor tests, test plan | `test: add MQ-2 baseline test` |
| `chore:` | setup, config, cleanup | `chore: update gitignore` |

Good: `feat: switch fan on in auto mode`
Bad: `changes`, `stuff`, `final version 2`

Mention the requirement when relevant, e.g. `feat: buzzer within 1 s (FR4)`.

## 4. Workflow step by step
1. Pick an issue from the project board and move it to **Doing**.
2. Create your branch from `main` (see above).
3. Work and commit often.
4. Before pushing, make sure the firmware builds (PlatformIO checkmark).
5. Push your branch:

       git push -u origin firmware-buzzer

6. Open a Pull Request on GitHub. Write what you changed and how you tested it, and link the issue (e.g. `Closes #5`).
7. Ask a teammate to review. The reviewer must be someone other than the author.
8. Fix review comments, push again, and the reviewer approves.
9. Merge (use "Squash and merge" to keep history tidy), delete the branch, and move the issue to **Done**.

## 5. Pull Request checklist
- [ ] Builds without errors
- [ ] Tested on hardware (or explained why not)
- [ ] Requirement ID mentioned (e.g. FR4)
- [ ] No passwords or secrets committed
- [ ] Docs updated if pins or behaviour changed (`pinout.md`, `test-plan.md`)

## 6. Reviewing someone else's PR
- Read the code and check the checklist above.
- If possible, flash it and try it.
- Be specific and kind. Suggest, do not just criticise.

## 7. Code conventions
- One module = one `.h` and one `.cpp` (`sensors`, `alarm`, `actuators`, `comms`).
- All GPIO numbers live in `include/pins.h`, nowhere else.
- Use `millis()` timing, not `delay()`, in the main firmware (`delay()` is fine in sensor tests).
- Thresholds and intervals are variables or constants, not magic numbers in the middle of code.

## 8. Resolving conflicts
If GitHub says your branch has conflicts, update it from `main`:

    git checkout main
    git pull
    git checkout your-branch
    git merge main

Fix the marked conflicts in VS Code, then `git add .`, `git commit`, and push. If unsure, ask the team before guessing.

## 9. Help
Stuck on Git? Ask in the group chat before force-pushing or deleting anything.
