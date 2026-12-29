# AGENTS.md

## Purpose

`agxx` is AlgoGators' shared C++23 quantitative computing library. It provides reusable mathematical, statistical, financial, and data-processing functionality to applications such as Praxis, Pacemaker, and Forge.

Keep it independent, modular, lightweight, and easy to test.

## Architecture and Boundaries

- **common/** — Shared types, concepts, constants, and general utilities. Avoid application-specific abstractions.
- **math/** — General mathematical operations, statistics, linear algebra, optimization, and numerical methods.
- **data/** — Time-series operations, rolling windows, transformations, normalization, and data utilities.
- **indicators/** — Reusable quantitative indicators such as moving averages, momentum, and volatility.
- **signals/** — Mathematical signal detection such as crossovers, thresholds, and divergences.
- **finance/** — Financial calculations including returns, risk metrics, portfolio mathematics, and pricing.
- **strategies/** — Only include genuinely reusable, execution-independent strategy algorithms. Do not introduce trading lifecycle or execution abstractions.

### Dependency Rules

- Applications depend on `agxx`, never the reverse.
- Prefer composable functions and simple C++ types over elaborate abstractions.
- Prefer `std::span` for non-owning contiguous inputs.
- Prefer stateless functions. Stateful mathematical algorithms are acceptable when incremental computation is beneficial.
- Use C++23 and templates selectively.
- Avoid unnecessary dependencies and premature generalization.
- Use dependencies when it makes sense, like Eigen for linear algebra.

## Development Principles

1. **Tests first:** Define expected behavior and write tests before implementing functionality.
2. Implement the smallest solution that satisfies the tests.
3. Keep public interfaces explicit and documented.
4. Test boundary conditions, invalid inputs, numerical stability, and correctness.
5. Benchmark performance-sensitive functionality rather than optimizing speculatively.
6. Keep implementations independently testable and deterministic where possible.
7. Do not introduce features or abstractions without a concrete use case.

## Quality Standards

- C++23.
- CMake and Ninja.
- Consistent formatting and naming.
- No unnecessary copies or allocations.
- Explicit error-handling semantics.
- Unit tests for all public functionality.
- No silent handling of invalid inputs unless explicitly documented.
- Code as comments - no unnecessary comments except for TODOs for later agents.

When uncertain about where functionality belongs, prefer the most general appropriate layer and avoid introducing dependencies between unrelated modules.
