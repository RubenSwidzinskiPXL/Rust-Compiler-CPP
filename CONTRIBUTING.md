# Contributing

Thanks for taking the time to contribute.

This repository contains a basic Rust compiler written in C++ as a university project. Contributions are welcome, but please keep in mind that the project is educational in nature and not a production-ready Rust implementation.

## Before You Start

- Open an issue before large changes so the direction is clear.
- Keep pull requests focused on one topic.
- Prefer small, reviewable changes over large rewrites.
- If you are fixing a bug, explain the failing behavior clearly.

## Local Setup

The project builds with `make` and expects standard C++ tooling plus `flex` and `bison`.

Typical setup on Linux:

```sh
sudo apt-get update
sudo apt-get install -y build-essential flex bison make
make
```

## Contribution Guidelines

- Follow the existing project structure and naming where possible.
- Do not mix unrelated refactors into a feature or bugfix PR.
- Update documentation when behavior or usage changes.
- If you add or change compiler behavior, include a small example input that shows what changed.
- Avoid committing generated or machine-specific files unless they are intentionally part of the project.

## Pull Requests

Please include:

- a short summary of what changed
- why the change is needed
- how you validated it
- any limitations, follow-up work, or known tradeoffs

If your change affects parsing, type checking, interpreting, or optimization, include a sample input file or snippet that demonstrates the behavior.

## Code Review Expectations

- Reviews should stay constructive and technical.
- Maintainers may request changes for scope, clarity, safety, or consistency.
- A PR may be closed if it is inactive, too large to review safely, or outside the project’s intended scope.
