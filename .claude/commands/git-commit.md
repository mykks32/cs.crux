# Git add and commit

Stage and commit the current changes for $ARGUMENTS (or the working tree, if no argument given), following this repo's commit conventions exactly.

## Rules

1. **Only stage files that are part of the actual work being committed.** If other files are already dirty in the working tree from unrelated, pre-existing edits, leave them alone — do not sweep them in with `git add -A` or `git add .`.
2. **Never cram unrelated changes into one commit.** Split into multiple commits grouped by logical concern (e.g. one problem per commit). If a single file mixes two unrelated concerns, stage it in hunks (`git add -p`) rather than committing the whole file at once.
3. **No `Co-Authored-By: Claude ...` trailer.** Do not add one.
4. **Every commit gets a Conventional Commits subject**, plus a body with bullet points explaining the why when the subject alone doesn't cover it:
   ```
   type(scope): short description

   - bullet: what changed and why (omit the body entirely if the subject says enough)
   ```
   Types: `feat` · `fix` · `refactor` · `chore` · `docs` · `test`. Subject ≤ 72 chars, no trailing period.

   Scope = the path-like area being changed, matching existing history:
   - `dsa/ts`, `dsa/ts/stack`, `dsa/c++`, `dsa/c++/graph`, `dsa/python`, …
   - `core`, `dbms`, `oops`, `patterns` for the other top-level folders
   - omit for repo-wide changes (e.g. root `.gitignore`, `.claude/`)

   For DSA problems, put the problem in the description the way history does:
   - `feat(dsa/ts): [05] 289. Game of Life`
   - `feat(dsa/ts): [38] 57. Insert Interval [m]` (difficulty tag `[e]`/`[m]`/`[h]` optional)
   - `fix(dsa/ts/stack): 20. Valid Parentheses`
5. **Do not push.** Commit locally only; push only when explicitly asked.

## Sequence

1. `git status --short` and `git diff` (staged + unstaged) to see everything that's changed. `git log --oneline -10` to match this repo's existing message style.
2. Group the changes into logical commits. For each group: stage precisely (`git add <specific files>`, or `git add -p` for partial-file hunks), then commit with the format above.
3. Run `git status` after each commit to confirm only the intended files were included and nothing unrelated got swept in.
4. Report the commits made (`git log --oneline -<n>`).

## Example

```bash
git add dsa/c++/Problems/Graph/03-dijkstra/
git commit -m "feat(dsa/c++/graph): 03. dijkstra"
```
