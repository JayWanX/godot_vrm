# Contributing

Thank you for contributing!

## Workflow
1. Fork from the `dev` branch.
2. Submit your Pull Request targeting the `dev` branch.

## Prerequisites

To build and test the project, ensure you have the following installed:
- **C++ Compiler** (GCC, Clang, or MSVC)
- **`make`** and **[`scons`](https://scons.org/)** (for the build system)
- **[`clang-format`](https://clang.llvm.org/docs/ClangFormat.html)** (for C++ formatting and linting)
- **[`gdtoolkit`](https://github.com/Scony/godot-gdscript-toolkit)** (provides `gdformat` and `gdlint` for GDScript)
- **[Godot 4.3+](https://godotengine.org/)** (must be available in your PATH as `godot` for testing)

**This is a native Godot engine module, not a GDExtension.** The C++ sources in `src/` are compiled
together with the engine, so there is no standalone build step and no `godot-cpp` submodule.
Place this directory under the engine's `custom_modules/` (or `modules/`) and build the engine:

```bash
cd <godot-engine-source>
scons platform=<windows|linuxbsd|macos> target=<editor|template_debug|template_release>
```

The directory name must stay `vrm` so that the generated module registry matches the
`initialize_vrm_module` symbol in `register_types.h`.

## Building & Testing

The C++ code is built by the engine's build system (see above). The `Makefile` only wraps the
GDScript-side tooling:

| Command | Description |
|---------|-------------|
| `make test` | Runs the GDScript test suite headlessly in Godot. |
| `make format` | Formats all C++ and GDScript files. |
| `make lint` | Runs the linter to check for formatting and code issues. |
| `make check` | Runs format, lint, and test sequentially. |

**To test your changes locally:**
1. Rebuild the engine (see above) and run it against this project directory.
2. Either run `make test` or open the project folder directly in the rebuilt Godot editor.

> [!WARNING]
> The test suite is currently AI-generated. Be aware that it may not be perfectly accurate and can occasionally produce false positives. Evaluate test failures carefully.

## Folder Structure

- `src/` - C++ native engine module sources for high-performance physics.
- `register_types.{h,cpp}` - Module entry points (`initialize_vrm_module` / `uninitialize_vrm_module`).
- `config.py` / `SCsub` - SCons build glue for compiling this directory as an engine module.
- `addons/` - GDScript and plugin assets for Godot.
  - `addons/vrm/` - Core VRM importer, exporter, and UI scripts.
  - `addons/mtoon/` - Standalone MToon shader implementation.

## Guidelines
- Keep PRs focused.
- Run `make check` before committing to ensure everything works properly.
