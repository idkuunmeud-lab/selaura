# Android ARM64 Port Status

This document tracks the Android work on the `gold-aether-android-port` branch.

## Changes in this branch

- Android is identified separately in the root CMake configuration.
- The Windows proxy loader and Windows-only sample plugin are no longer added to non-Windows builds.
- The runtime only compiles `platform/windows.cpp` on Windows.
- Windows import libraries (`runtimeobject.lib` and `version.lib`) are linked only on Windows.
- ARM64 builds no longer attempt to scan for or install the existing x64 Windows hook signatures.

## Important limitation

This is a build-separation and crash-prevention step, **not a working Android client yet**. On ARM64, `InitHooks()` deliberately logs that hook installation is disabled. The existing patterns in `src/hooks/hooks.cpp` begin with x64 instruction sequences and are not valid AArch64 signatures.

## Remaining work before Android runtime functionality

1. Confirm that the third-party `safetyhook` dependency and every transitive dependency compile for Android `arm64-v8a`.
2. Add an Android/LeviLauncher loading entry point and a concrete Android platform implementation.
3. Identify version-matched AArch64 hook sites for the installed Bedrock build; verify each target and function ABI before enabling hooks.
4. Audit the SDK wrappers for architecture-independent layouts versus Windows-only assumptions.
5. Add ARM64 hook tests and run the Android NDK workflow. A successful CMake configure alone is not sufficient.
6. Only after those checks, add module/UI integration and package a launcher-loadable artifact.

## Safety rule for hooks

Do not enable the existing Windows signatures on ARM64, and do not guess replacement byte patterns. A wrong native hook can crash the game or corrupt process state. Keep ARM64 hook installation disabled until signatures and calling conventions are verified against the target build.
