# Clang-tidy

All code must pass `clang-tidy` checks according to the settings in [`.clang-tidy`](../../.clang-tidy).

There is a Continuous Integration job that runs clang-tidy on pull requests. The CI will check:

- All changed C++ files (`.cpp`, `.h`, `.ipp`) when only code files are modified
- **All files in the repository** when the `.clang-tidy` configuration file is changed

This ensures that configuration changes don't introduce new warnings across the codebase.

## Installing clang-tidy

The [Nix development shell](../build/nix.md) provides `clang-tidy` at the [tested version](../build/environment.md#tested-compiler-versions).

## Running clang-tidy locally

Before running clang-tidy, you must generate the files it depends on:

- the protobuf headers;
- with `-Drust=ON`, the cxxbridge headers from the Rust crates.

To generate them:

1. Configure the project as described in [`BUILD.md`](../../BUILD.md).
   To run `run-clang-tidy` yourself, use `-Dpch=OFF` unless the build directory has already been built,
   since clang-tidy needs the precompiled headers that the compile commands refer to.
   The pre-commit hook below doesn't need that.
2. Build the `tidy_prerequisites` target:

```bash
cmake --build build --target tidy_prerequisites
```

### Via pre-commit (recommended)

If you have already installed the [`pre-commit`](../../CONTRIBUTING.md#pre-commit-hooks) hooks, you can run clang-tidy on your staged files using:

```
TIDY=1 pre-commit run clang-tidy
```

This runs clang-tidy locally with the same configuration/flags as CI, scoped to your staged C++ files. The `TIDY=1` environment variable is required to opt in — without it the hook is skipped.
Like the CI job, which builds with `-Dpch=OFF`, it leaves out the precompiled headers, so it works whether or not the build directory has built them.

You can also have clang-tidy run automatically on every `git commit` by setting `TIDY=1` in your shell environment:

```
export TIDY=1
```

With this set, the hook will run as part of `git commit` alongside the other pre-commit checks.

### Manually

Then run clang-tidy on the whole project:

```
run-clang-tidy -p build -allow-no-checks
```

This will check every file in the compile commands of your `build` directory.
Generated sources in the build directory have their own `.clang-tidy` that turns the checks off.
Headers are checked on their own, which requires the `verify_headers` CMake option (ON by default).
If you wish to automatically fix whatever clang-tidy finds _and_ is capable of fixing, add `-fix -format` to the above command:

```
run-clang-tidy -p build -quiet -fix -format -allow-no-checks
```

`-format` reformats the fixed code with [`.clang-format`](../../.clang-format); without it the fixes are inserted in LLVM style and the `clang-format` hook rewrites them afterwards.
