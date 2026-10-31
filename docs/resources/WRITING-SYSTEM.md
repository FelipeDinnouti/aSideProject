# Writing System

> Status: Active

## Purpose

This document defines the standard style and structure for all reference and guide files in `docs/resources/`. These files teach concepts, explain mechanics, and point at the right tools — but leave the actual building to the reader.

## Philosophy

A good reference file answers: **"What is this, why does it work, and where do I look next?"**

It does **not** answer: "Here, copy-paste this."

The reader should finish each file understanding the *shape* of the solution well enough to build it themselves. If they can't, the file failed — not the reader.

## File Anatomy

Every resource file follows this skeleton:

```markdown
# [Topic Name]

> One-line summary of what this file covers.

## Overview

2-4 sentences. What the concept is, where it shows up, why it matters.

## The Model

Core explanation. Break the concept into its named parts. Give each part:
- What it is (definition)
- What it holds or does (role)
- How it connects to other parts (relationships)

Use ASCII diagrams or simple tables when the structure matters more than the prose.

## Key Terms

| Term | Meaning |
|------|---------|
| ... | ... |

Only include terms that a reader would need to look up or remember.

## How It Works (Narrative Walkthrough)

Step through the concept in order. One step per subsection.
Explain the *why* at each step, not just the *what*.

If a step involves code, describe what the code does and where the reader
would write it — do not paste a complete block. Partial snippets (2-5 lines)
are fine when they clarify a specific mechanism.

## Common Mistakes

What trips people up. Each entry:

- **Mistake**: Short description of the error.
- **Why it happens**: The mental model gap that causes it.
- **Fix**: What to check or change.

Limit to 3-5 entries. If there are more, the overview probably needs work.

## See Also

Links to related files, external references, or the next file in a learning sequence.

Format:
- `[Related Topic](path)` — one-line reason to read it.
```

## Rules

1. **Explain, don't demonstrate.** The goal is mental models, not working code.
   Describe what a function does and when to call it, rather than writing it out.

2. **Partial snippets over complete blocks.** When a code fragment clarifies a
   single idea (a function signature, a type definition, a config line), include it.
   If it exceeds ~8 lines, describe it instead.

3. **Name the parts.** Readers remember structure by name. If a concept has
   components, give them names and a table. "The engine has four parts:
   Loader, Solver, Emitter, Renderer" beats a paragraph of prose.

4. **One idea per step.** In walkthroughs, each step changes exactly one thing.
   If two things change at once, split it.

5. **Anticipate the next question.** After explaining how something works,
   the reader's natural follow-up is "but what about X?" Address that
   briefly or point them to the next file.

6. **Keep it revisable.** Write so that any section can be rewritten without
   touching the others. Avoid forward references like "as we'll see in Step 5"
   inside Step 2.

7. **Tables for lookup, prose for understanding.** Use tables for reference
   data (terms, properties, options). Use paragraphs for explanations.

## Audience

Write for someone who:
- Has read the file's prerequisites (stated at the top if relevant).
- Wants to understand the concept, not just use it.
- Will build the implementation themselves after reading.

Do **not** assume:
- They have the project open in an editor.
- They remember every prior file in this series.
- They know the library or framework internals.

## Formatting Conventions

- **Bold** for key terms on first use in a section.
- `Code font` for types, function names, file paths, and CLI commands.
- ASCII diagrams use `box drawing` characters (─ │ ┌ ┐ └ ┘ ├ ┤ ┬ ┴ ┼).
- Diagrams are optional — only when the relationship isn't obvious from prose.
- Maximum heading depth: `###`. If you need `####`, the section is too long.

## Example: Minimal Entry

```markdown
# Kinematics: Position and Velocity

> How objects move through space over time.

## Overview

Every object in a physics simulation has a position and a velocity.
Position is where it is. Velocity is how position changes per unit of time.
The relationship between them is the simplest equation in simulation.

## The Model

| Part | Role |
|------|------|
| Position | The object's current coordinates (x, y). |
| Velocity | The rate of change of position (dx/dt, dy/dt). |
| Delta Time | The time step between updates, usually `dt`. |

## How It Works

Each frame, the engine adds velocity to position:

  newPosition = position + velocity × dt

This is called **Euler integration**. It is fast, simple, and slightly wrong
— it assumes velocity is constant over the time step. For most simulations,
the error is negligible at 60 FPS.

## Common Mistakes

- **Mistake**: Position jumps wildly after a lag spike.
- **Why it happens**: `dt` is large when the frame takes long.
- **Fix**: Clamp `dt` to a maximum (e.g., 1/30s) or use a fixed time step.

## See Also

- `[Forces and Acceleration](forces.md)` — what changes velocity.
- `[Fixed vs. Variable Timestep](timestep.md)` — when Euler isn't enough.
```
