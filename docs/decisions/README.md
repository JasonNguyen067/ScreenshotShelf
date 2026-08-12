# Decision Records

One short file per meaningful decision. Name them `NNNN-short-title.md`.

Write one whenever you choose between real alternatives — an ownership model, a smart
pointer type, a threading approach, an abstraction boundary. Not for trivia.

**Why this exists:** the goal of this project is that you can rebuild and explain its
important pieces without AI. You cannot write one of these without actually
understanding the tradeoff, and re-reading them later is retrieval practice. They also
tell a future session (human or AI) why the code is the way it is, so nobody
accidentally undoes a deliberate choice.

Keep them short. Four or five sentences is plenty.

---

## Template

```markdown
# NNNN — <title>

**Date:** YYYY-MM-DD
**Status:** accepted | superseded by NNNN

## Context
What situation forced a choice?

## Options considered
- A — ...
- B — ...

## Decision
We chose X.

## Why
The tradeoff that decided it.

## Consequences
What this makes easy, and what it makes harder later.
```
