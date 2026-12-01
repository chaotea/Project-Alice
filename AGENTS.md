# Repository Guidelines

## Project Structure & Module Organization

Project Alice is a C++20/CMake application. Core game code lives in `src/`, grouped by domain (`ai/`, `economy/`, `gui/`, `map/`, `network/`, `parsing/`, and others). Keep headers and implementations together in the relevant domain. `tests/` contains Catch2 unit and integration tests. Runtime resources are under `assets/` (fonts, images, localisation, Lua, shaders, and SVGs), while contributor and architecture notes live in `docs/`. Supporting executables have top-level directories such as `Launcher/`, `ParserGenerator/`, and `SaveEditor/`; third-party projects are managed under `dependencies/`.

## Build, Test, and Development Commands

- `cmake -B build -DCMAKE_BUILD_TYPE=Debug` configures a local debug build and fetches required dependencies.
- `cmake --build build --parallel --target AliceIncremental` builds the developer-friendly target with smaller translation units.
- `cmake --build build --parallel --target Alice` builds the unity-style target used by CI; run this before submitting substantial changes.
- `cmake --build build --parallel --target launch_alice` builds the launcher.
- `cmake --build build --parallel --target tests_project && ctest --test-dir build --output-on-failure` builds and runs the Catch2 suite.

Running the game requires an existing Victoria 2 installation. Copy the repo's `assets/` directory into that installation and launch with the installation as the working directory. After updating runtime assets, copy the changed files and rebuild scenarios before testing. See [the contributor guide](docs/contributing.md) for platform dependencies and debugger setup.

## Architecture References

- [Logistics](docs/feature_logistics.md) describes supply behavior implemented in `src/logistics/`.
- [Scenario loading order](docs/scenario_loading_order.md) documents scenario initialization.
- [Parser generator](docs/parser_generator.md) and [data container serialization tags](docs/datacontainer_serialization_tags.md) cover generated code and serialization conventions.

## Coding Style & Naming Conventions

Match surrounding C++ style: tabs for indentation, braces on the same line, `snake_case` functions and variables, and lowercase namespaces. Use `.hpp` for headers and `.cpp` for implementations. Prefer domain-specific files over expanding unrelated modules. No repository-wide formatter is configured, so avoid cosmetic reformatting and preserve local conventions. Do not hand-edit generated `*_generated.hpp` files; update their source definitions or generator instead.

## Testing Guidelines

Add tests to a focused `tests/*_tests.cpp` file using Catch2 `TEST_CASE`, `SECTION`, and `REQUIRE`. Give cases descriptive names and tags consistent with nearby tests. Cover regressions and edge cases, then run the full `ctest` command above. The project does not specify a numeric coverage threshold.

## Commit & Pull Request Guidelines

Recent commits use concise, imperative, lowercase summaries such as `fix a few edge cases for borders`; keep each commit focused. Pull requests should explain the behavior changed, testing performed, and any asset or scenario-rebuild requirements. Link related issues and include screenshots or short recordings for visible UI, map, or rendering changes. Ensure both the relevant tests and the `Alice` target build successfully.
