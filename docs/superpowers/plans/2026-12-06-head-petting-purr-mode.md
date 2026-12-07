# Head-Petting Purr Mode Implementation Plan

> **For agentic workers:** This plan was executed in the current Windows checkout; no commit was requested.

**Goal:** Add a saved purr mode that plays only while the cat's head is being petted.

**Architecture:** Preserve integer values 0–2 and add value 3. Pass head-petting intensity separately through the existing shared/macOS mood functions; the new mode uses only that signal. Add the option to each platform's existing dropdown.

**Tech Stack:** Shared C++17 audio logic, Windows/GTK settings, Swift settings, existing C++ and Swift persistence.

**Spec:** [head-petting-purr-mode.md](../specs/2026-12-06-head-petting-purr-mode.md)

## Global Constraints

- Keep the existing purr modes and their saved values unchanged.
- Anger or dizziness continues to stop purring.
- Keep settings behavior and labels synchronized across macOS, Windows, and Linux.
- Add no audio assets or dependencies.

## Review Focus

- Body-only petting and sleep remain silent in mode 3; test both.
- Head petting reaches the existing purr envelope; test the threshold.
- Invalid persisted values retain the existing fallback; test mode decoding.
- Anger and dizziness still silence every mode; retain regression assertions.
- Existing modes 0–2 preserve their outputs; retain current tests.

### Task 1: Shared mode and mood logic

**Files:** `shared/KeySound.hpp`, `tests/key-sound/key_sound_test.cpp`

- [x] Add a failing test for mode 3 and its head-only behavior.
- [x] Run the test and confirm it fails because the new mode/API is missing.
- [x] Add mode value 3 and use separate head intensity only for that mode.
- [x] Run the shared key-sound test.

### Task 2: Platform settings and mood inputs

**Files:** `Sources/KeySound.swift`, `Sources/CatPhysics.swift`, `Sources/AppDelegate.swift`, `Sources/OverlayWindow.swift`, `windows/src/CatPhysics.hpp`, `windows/src/KeySoundPlayer.hpp`, `windows/src/main.cpp`, `linux/src/CatPhysics.hpp`, `linux/src/KeySoundPlayer.hpp`, `linux/src/main.cpp`

- [x] Raise the saved-value clamp to 3 and add translated option labels to each existing dropdown.
- [x] Pass head-petting intensity to the shared mood logic on all three platforms.
- [x] Build and verify the installed Windows executable.

### Task 3: Project record and delivery

**Files:** `docs/PRODUCT_PROGRESS.md`

- [x] Record the local feature and its three-platform scope.
- [x] Install and launch the Windows build requested by the user.
