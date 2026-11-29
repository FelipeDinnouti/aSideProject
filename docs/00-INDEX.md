# ProjectBootstrap Documentation Index

> Start here. This index tells you what to read based on what you're doing.

## Quick Navigation

| If you're... | Read this first |
|---|---|
| New to the project | `01-vision/Specification.md` -> `02-architecture/Architecture.md` |
| Implementing a feature | `02-architecture/Architecture.md` |
| Fixing a bug | Relevant module in `src/` |
| Setting up the build | `06-ops/Build Guide.md` |
| Integration testing | `06-ops/Integration Testing.md` |
| An AI agent | `AGENTS.md` -> `memory/` -> `07-ai-collaboration/Agent Workflow.md` (v2 YOLO) |
| Which agent to use? | `opencode.json` `[agent]` -> `.opencode/agents/*.md` (project-lead, code-writer, code-reviewer, architecture-consultant, documentation-sync, ui-reviewer) |
| Planning work | `04-planning/Release Plan.md` -> `04-planning/Roadmap.md` |
| Font rendering / crispress | `05-reference/Raylib Notes.md#crisp-font-rendering--directives` |
| Coding conventions | `07-ai-collaboration/Convention Reference.md` |
| Writing reference guides | `resources/WRITING-SYSTEM.md` |

## Document Map

```
docs/
├── 00-INDEX.md                           ◀ YOU ARE HERE
├── 01-vision/                            # Why this project exists
│   └── Specification.md                  # Project overview, design goals
├── 02-architecture/                      # How it works
│   └── Architecture.md                   # Module organization, dependency graph
├── 04-planning/                          # Project management
│   ├── Roadmap.md                        # Release milestones and timeline
│   └── Release Plan.md                   # Current release scope and backlog
├── 05-reference/                         # External context
│   ├── Raylib Notes.md                   # Raylib patterns and conventions
│   ├── C++ Review Notes.md               # First build failure: bugs, design, CMake, feedback loop
│   └── GDB Notes.md                      # Debugging: bt/up/list workflow, breakpoints, core dumps
├── 06-ops/                               # Operations
│   ├── Build Guide.md                    # Build and run instructions
│   └── Integration Testing.md            # xdotool-based GUI automation
├── 07-ai-collaboration/                  # Agent/AI workflows
│   ├── Agent Workflow.md                 # v2 YOLO orchestrated: Lead + 5 subagents, lanes/gates
│   └── Convention Reference.md           # Naming, file structure, coding patterns
└── resources/                            # Reference guides and learning materials
    └── WRITING-SYSTEM.md                 # Style guide for writing resource files
memory/
├── State.md                              # Snapshot — version, builds, decisions summary
├── Active.md                             # Granular checklist (ephemeral)
├── decisions.md                          # Decision log
└── Index.md                              # Memory file index
```

## Quick Reference Links

- **Build commands**: See `06-ops/Build Guide.md`
- **Coding conventions**: See `07-ai-collaboration/Convention Reference.md`
- **Development history**: See `memory/` + `memory/decisions.md`
- **Integration testing**: See `06-ops/Integration Testing.md` + `scripts/test_helpers.sh`
