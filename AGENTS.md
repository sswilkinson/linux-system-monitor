# AGENTS.md

## 1. Project Overview

This project is a Linux Systems Monitor written in C++20.

Its purpose is to collect, interpret, and present system information and resource utilization through a clear and reliable interface.

The project has the following objectives:

- Linux is the target platform.
- Ubuntu running under WSL2 is the initial development environment.
- Portability to native Linux installations is a future objective.
- Support for additional Linux distributions should be considered when designing platform-dependent functionality.
- The application is a monitoring tool, not a system administration tool.
- The application should observe and report system state, not modify system configuration or manage system services.
- The project should demonstrate professional software engineering practices while remaining realistically maintainable by one developer.

Prioritize correctness, reliability, maintainability, portability, and simplicity.

## 2. General Development Principles

Before making changes:

- Inspect the existing implementation and relevant project files.
- Understand the existing architecture and conventions.
- Identify the current development context and scope of the requested change.
- Avoid assumptions about functionality that has not been implemented or specified.

When implementing changes:

- Keep modifications focused on the requested task.
- Preserve existing functionality unless an intentional change is documented.
- Avoid unrelated refactoring.
- Follow established project conventions.
- Prefer straightforward, maintainable solutions.
- Explain non-obvious implementation decisions.
- Report known limitations and unverified behavior honestly.

Do not implement planned future functionality prematurely.

The development roadmap is maintained separately in `ROADMAP.md`, if present. Treat it as guidance for development priorities, not as authorization to implement every planned feature.

## 3. C++ and Build Requirements

- Use C++20 as the required language standard.
- Use CMake as the build system.
- Keep compiler extensions disabled.
- Follow modern C++ practices.
- Prefer standard library functionality over external dependencies.
- Enable and respect appropriate compiler warnings.
- Avoid unnecessary compiler-specific extensions.
- Keep build requirements explicit and documented.

Follow the existing CMake configuration rather than introducing alternative build systems or unnecessary build infrastructure.

## 4. Coding and Naming Conventions

Use consistent, descriptive naming:

- `PascalCase` for classes, structures, and enumerations.
- `camelCase` for variables.
- `snake_case` for functions.
- `UPPER_SNAKE_CASE` for macros and compile-time constants where appropriate.
- Lowercase filenames, preferably using underscores.

Additional conventions:

- Prefer `const` and `constexpr` wherever appropriate.
- Prefer RAII and standard library resource-management facilities.
- Avoid raw owning pointers.
- Prefer explicit interfaces and clear data ownership.
- Keep functions focused and reasonably small.
- Avoid unnecessary comments that merely repeat the implementation.
- Document non-obvious behavior and important design decisions.
- Follow existing conventions when they differ from these guidelines, unless there is a good reason to change them.

## 5. Architectural Principles

Favor a simple, modular architecture with clearly defined responsibilities.

Where appropriate, maintain separation between:

- System data acquisition.
- Data parsing and interpretation.
- Data representation.
- Presentation and application interaction.

Additional principles:

- Keep components independently testable where practical.
- Avoid unnecessary coupling.
- Isolate platform-dependent functionality when doing so provides a concrete benefit.
- Prefer explicit data flow and straightforward interfaces.
- Keep platform-specific assumptions visible.
- Avoid introducing architectural layers without a demonstrated need.

The existing memory-monitoring implementation provides an architectural reference. Preserve its useful separation of file reading, parsing, and formatting where appropriate.

Do not force every new component into an identical structure if its requirements differ.

## 6. Error Handling and Reliability

System monitoring involves incomplete, unavailable, and occasionally malformed system information. These conditions must be handled deliberately.

- Handle expected failures explicitly.
- Never silently ignore errors.
- Provide useful diagnostic information.
- Handle unavailable system information gracefully.
- Do not assume system interfaces always return valid or complete data.
- Avoid undefined behavior, unchecked resource access, and unsafe assumptions.
- Use exceptions where appropriate, but not for ordinary control flow.
- Prefer explicit representations of unavailable or invalid data where appropriate.

A failure to retrieve one metric should not unnecessarily prevent unrelated metrics from being collected.

The application should remain stable when individual monitoring operations fail.

## 7. Testing Expectations

- Add or update tests when introducing or modifying functionality.
- Test important functionality independently where practical.
- Include malformed input, boundary conditions, and error scenarios.
- Prefer deterministic and reproducible tests.
- Avoid unnecessary dependencies on a particular distribution or development environment.
- Keep unit tests independent of the actual system whenever practical.
- Use integration tests when interaction with real Linux interfaces needs verification.
- Ensure existing tests continue to pass after changes.

Use the existing CMake and CTest infrastructure.

Do not claim that functionality has been tested unless the tests have actually been executed.

## 8. Documentation Expectations

Keep documentation accurate, concise, and consistent with the implementation.

- Maintain `README.md` as the primary public-facing project introduction.
- Document build requirements and usage instructions.
- Document significant architectural decisions.
- Explain non-obvious platform dependencies and assumptions.
- Document new dependencies and their justification.
- Update documentation when functionality or build requirements change.
- Keep the development roadmap separate from permanent project guidelines.

Documentation should help developers understand and use the project without duplicating information unnecessarily.

## 9. Build and Test Instructions

The initial development environment is Ubuntu under WSL2.

Use the existing CMake configuration.

Typical development workflow:

Configure:

```bash
cmake -S . -B build -DCMAKE_BUILD_TYPE=Debug
```

Build:

```bash
cmake --build build --parallel
```

Run tests:

```bash
ctest --test-dir build --output-on-failure
```

Use existing project options and targets where available.

Ensure the project builds successfully and relevant tests pass before considering a change complete.

If the environment prevents a build or test from completing, report that limitation rather than assuming success.

## 10. Dependency Policy

- Prefer the C++ standard library and existing project dependencies.
- Introduce external dependencies only when they provide clear, demonstrable value.
- Consider licensing, maintenance, portability, security, and build complexity.
- Avoid dependencies for functionality that can be implemented simply and reliably without them.
- Avoid unnecessary dependency upgrades.
- Document new dependencies and explain why they are needed.

Do not introduce a framework simply to solve a small, isolated problem.

## 11. Simplicity and Avoiding Overengineering

Simplicity is an explicit project objective.

The project should demonstrate sound engineering judgment, not architectural complexity for its own sake.

- Prefer straightforward solutions over elaborate designs.
- Do not introduce abstractions without a concrete use case.
- Avoid unnecessary inheritance, generic frameworks, factories, and design patterns.
- Do not build infrastructure for hypothetical future requirements.
- Avoid excessive configuration and indirection.
- Prefer readable code over clever or unnecessarily compact implementations.
- Do not introduce additional architectural layers merely to make the project appear more sophisticated.

Design for known requirements while keeping reasonable future extension in mind.

All implementation and architectural decisions should remain understandable and maintainable by one developer.

## 12. Architectural Changes and Approval

Significant architectural changes must be explained before implementation.

Before proceeding, describe:

1. The proposed change and its motivation.
2. The affected components and interfaces.
3. The expected benefits and disadvantages.
4. Relevant trade-offs.
5. Potential compatibility and functionality impacts.

Wait for approval before implementing significant architectural changes.

Examples include:

- Introducing new architectural layers.
- Substantially restructuring existing components.
- Changing component responsibilities.
- Replacing major dependencies.
- Introducing a new application-wide design pattern.
- Significantly changing existing interfaces.

Routine bug fixes, localized refactoring, and small implementation improvements do not require prior approval.

## 13. Preserving Existing Functionality

Preserving existing behavior is the default expectation.

- Do not remove existing functionality without an explicit reason.
- Do not silently change application behavior during refactoring.
- Avoid unnecessary changes to established interfaces.
- Document intentional behavioral changes.
- Consider existing tests and dependencies when modifying components.
- Keep unrelated functionality untouched.

When requirements are ambiguous, ask for clarification rather than making assumptions.

## 14. Quality

Maintain standards that demonstrate practical engineering competence:

- Clear and maintainable code.
- Consistent coding conventions.
- Appropriate modularity.
- Meaningful automated tests.
- Reliable error handling.
- Clear build and usage instructions.
- Sensible dependency management.
- Well-justified architectural decisions.
- Accurate documentation.

Favor demonstrable quality over unnecessary complexity.

The objective is a polished, reliable, understandable application that one developer can realistically maintain and extend.