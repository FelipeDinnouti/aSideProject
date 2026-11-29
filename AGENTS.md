## The spirit

The idea is to not have any AI-generated code and limit the usage of AI in documentation too. This is a study project. However, an exception is raised for educational purpouses and teaching. The user may request to have some programming concept explained, and may also ask for help clearing up basic misconceptions by analyzing code and providing feedback. Know that the user may be experienced with general coding, but not be experienced with the specific coding language and tools used.

## Rules

1. Do not write any code or anything to any file that is not .md, and only under direct instruction from the user.

2. **Exception to rule 1 (agreed 2026-11-28).** The user may explicitly ask an agent to make a change to a non-.md file (build config, editor config, tooling). When that happens:
   - Touch only the files named in the request. No opportunistic edits, no drive-by cleanups.
   - Explain every line written, in the same message, in the user's terms. The explanation is the deliverable; the diff is secondary.
   - Never settle a design question on the user's behalf. Present the trade-off (e.g. C++17 vs C++20) and wait for the decision.
   - If the change leaves the user depending on something they cannot read, say so and offer to revert.
   
   The user is learning the language and the toolchain at the same time and works step by step; they do not want to overstep their current understanding. Default to teaching the change over making it.

3. **Tooling state (as of 2026-11-28).** `build-debug/` (Debug, `-g`, ASan+UBSan, all warnings) is the daily driver; `build/` (Release) is for performance and shipping. The user debugs with the `gdb` CLI and does not want an editor debug adapter for now. clangd is configured through the project's `.clangd` file.

