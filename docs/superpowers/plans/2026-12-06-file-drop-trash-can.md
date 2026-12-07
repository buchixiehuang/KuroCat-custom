# File Drop Trash Can Implementation Plan

> **Execution:** Native in the current KuroCat source snapshot. The user approved the design and asked to proceed. This checkout has no Git metadata, so work stays in the current source folder.

**Goal:** Let the cat hand out a small trash can during file drag; recycle a batch only when the drop lands on the can opening. Preserve skin imports and never permanently delete.

**Architecture:** Use the existing native file-drop routes on each platform. Windows and macOS also track desktop file drags to animate the can before the pointer reaches KuroCat; Linux starts the animation on GTK drag-enter. A platform-neutral C++ helper defines route precedence, safe-path validation, and can hit testing for Windows/Linux; Swift mirrors those small rules. Platform APIs perform the recoverable trash operation.

**Reference:** MiniCat `src/main.ts`, `src-tauri/src/file_drag.rs`, `src/catEngine.ts` (MIT; behavior and layering reference only).

## File map

- `shared/FileTrash.hpp`: small testable route/path/hit rules shared by Windows and Linux.
- `tests/file-drop/file_trash_test.cpp`: regression coverage for route precedence, safe paths, and the can hit threshold.
- `windows/src/main.cpp`, `windows/src/CatPhysics.hpp`, `windows/src/CatRenderer.hpp`: Explorer drag tracking, safe drop routing, recycle-bin call, and animated can layers.
- `linux/src/main.cpp`, `linux/src/CatPhysics.hpp`, `linux/src/CatRenderer.hpp`: GTK URI drag lifecycle, GIO trash operation, and matching animated can layers.
- `Sources/OverlayWindow.swift`, `Sources/AppDelegate.swift`, `Sources/CatPhysics.swift`, `Sources/CatRenderer.swift`: macOS file URL drag lifecycle, system Trash operation, and matching animated can layers.
- `Resources/Info.plist`, `Sources/AppDelegate.swift`, `windows/resource.rc`, `windows/app.manifest`, `windows/src/main.cpp`, `linux/src/main.cpp`: v1.7.4 fields required by the project rule; also search and update related hard-coded version fallbacks/log markers.
- `docs/PRODUCT_PROGRESS.md`: local feature and version record.

## Review focus

- Dropping outside the visible can never recycles a file; do not infer intent from drag-enter alone.
- Dropping onto the can explicitly requests recycle; a skin dropped elsewhere keeps the existing import behavior.
- Reject relative, missing, filesystem-root, and user-home targets. Directories and multi-file drops remain supported.
- A failed/partial platform operation must not show the success gulp for files that were not moved.
- Click-through and elevated-window drop handling continue to work while the can is visible.
- Version strings, crash marker, and changelog describe the local 1.7.4 build; do not create a remote release.

### Task 1: TDD the shared drop contract

**Files:** `tests/file-drop/file_trash_test.cpp`, then `shared/FileTrash.hpp`.

1. Write assertions first for `filetrash::classifyDrop(overCan, isSkin)`: `(true, true/false) -> Trash`, `(false, true) -> ImportSkin`, `(false, false) -> Ignore`.
2. Write assertions for `filetrash::isSafeTrashTarget(path, home)`: accept an existing ordinary file/directory under a temporary test directory; reject empty/relative/missing paths, filesystem root, and the supplied home path.
3. Write assertions for `filetrash::isTrashCanHit(progress, bounds, point)`: false until `progress >= 0.55`, then true only inside the opening rectangle plus the fixed 18-unit hit margin.
4. Run the new test and confirm it fails because the helper is absent.
5. Implement only these helpers; rerun the test and expect all assertions to pass.

### Task 2: Add per-platform recoverable file operations and drop routing

**Files:** `windows/src/main.cpp`, `linux/src/main.cpp`, `Sources/OverlayWindow.swift`, `Sources/AppDelegate.swift`.

- Route the native drop location through Task 1. If the opening is hit, send all validated paths to the OS trash API; otherwise retain current `.kurocat` / keyboard-skin import routing and ignore ordinary files.
- Windows: keep `WM_DROPFILES`/`DragAcceptFiles`; detect Explorer shell drags while the left button is held, temporarily allow drop hit-testing, and call `SHFileOperationW(FO_DELETE, FOF_ALLOWUNDO)` for validated paths. Return result to the UI thread; no permanent-delete fallback.
- macOS: accept local file URLs for the duration of a drag, preserve skin import outside the can, and call `FileManager`/AppKit's Trash operation asynchronously; report per-path partial failures.
- Linux: add GTK drag-motion/leave feedback and use `g_file_trash` for validated paths; complete operations before showing success and preserve skin imports outside the can.
- Cap each drag batch at 4096 paths and execute potentially slow file operations away from the render/UI loop where platform APIs allow it.

### Task 3: Animate and draw the can across all renderers

**Files:** `windows/src/CatPhysics.hpp`, `windows/src/CatRenderer.hpp`, `windows/src/main.cpp`; matching Linux and Swift files listed in the file map.

- Add drag-active, target-side, cursor target, item count, and swallow-feedback state to each platform's existing physics/render state; update it from native drag events.
- Animate the can from behind the cat, keep it on the cursor-facing side within the canvas, open the lid over the opening, and retract it when the drag leaves/ends.
- Draw behind/front portions in matching renderer order so the nearest paw rests on the rim; use the approved neutral slate palette, with a leaf-green opening only on a valid hover.
- Play the gulp/success feedback only after the platform trash API reports a moved item; on error use each platform's existing localized toast/status pattern.
- Verify old skin-drop behavior through existing handlers and a focused manual drop check on Windows.

### Task 4: Bump local version, document, build, and install

**Files:** version fields in the file map, `docs/PRODUCT_PROGRESS.md`, and any version-specific changelog blocks found by `rg`.

- Bump product version to `1.7.4` and Windows file/product version to `1.7.4.0`; macOS bundle build number becomes `174`.
- Add a concise three-language changelog entry stating the new trash-can drag interaction.
- Update product progress as a local build, leaving current online-release status at v1.7.3.
- Run the new file-drop regression test, the required project checks from `AGENTS.md`, and the Windows MSVC build.
- Install the Windows build to the existing `D:\Program Files (x86)\Kurocate` directory after preserving the current executable backup; compare source/install SHA-256 and relaunch.
- Record macOS/Linux native build limits if the Windows host cannot build those targets.

## Plan self-review

- All design requirements map to Tasks 1–4; the explicit can-opening hit test is covered before OS mutation.
- Existing skin imports are preserved when the drop does not target the can; an explicit drop on the can is treated as recycle intent.
- Windows, Linux, and macOS each have native drop, file-operation, and renderer coverage; no React/Next.js code or new dependencies are planned.
- The only destructive API permitted is the platform's recoverable trash operation, guarded by shared path validation and success/error reporting.
