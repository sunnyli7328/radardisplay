# AGENTS.md

## Scope

This file defines repository-local constraints for agents working in this project only.
It applies to all code, UI, build, and refactoring work under this repository.

## Project Baseline

- This repository is a `Qt 5.12` desktop application built with `qmake`.
- The current primary build entry is [TowerDisplay_01.pro](D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro).
- The application is a radar display/control project with a `QWidget`/`.ui` based UI architecture.
- Unless the user explicitly requests otherwise, keep the existing stack and evolve it in place.

## Non-Negotiable Build Rules

- Use `qmake` as the build system for project changes. Do not migrate the project to `CMake` or another build system unless the user explicitly asks for that migration.
- Keep `Qt 5.12` compatibility. Do not introduce APIs that require Qt 6 or newer toolchains.
- When adding source files, headers, forms, or resources, update the `.pro` file explicitly and keep entries grouped and readable.
- Prefer minimal, local `.pro` changes over build-system restructuring.
- Do not hand-edit generated build artifacts or IDE artifacts.

Files and directories that should not be treated as hand-edited source:

- `GeneratedFiles/`
- `debug/`
- `release/`
- `Makefile`
- `Makefile.Debug`
- `Makefile.Release`
- `.qmake.stash`
- `.qtcreator/`
- `.qtc_clangd/`

## Qt Engineering Rules

- Prefer Qt-native patterns over custom infrastructure when Qt already provides a solid solution.
- Use `QObject` parent-child ownership where appropriate instead of ad hoc manual lifetime management.
- Keep UI work on the GUI thread. Do not perform blocking I/O, long calculations, or heavy parsing in UI event handlers.
- For worker objects moved to `QThread`, interact through signals and slots rather than direct cross-thread calls.
- Avoid mixing transport, parsing, rendering, and widget event handling in one class unless the change is very small and local.
- If a widget class is growing beyond a clear UI responsibility, extract supporting logic into focused helper or module classes.
- Prefer Qt types and facilities where they improve consistency in this codebase, such as:
  - `QString`, `QByteArray`, `QVector`, `QMap`
  - `QSettings`, `QFile`, `QDir`, `QTimer`
  - signals/slots, event filters, model/view, layout management
- Use the newer function-pointer `connect` syntax for new or touched code unless compatibility with an existing local pattern makes that impractical.
- Keep signal-slot ownership and teardown safe. Thread shutdown and object deletion paths must be explicit and stable.

## UI And Component Guidance

- Default to Qt native UI libraries and controls first.
- Prefer `QWidget`, `QMainWindow`, `QDialog`, `.ui` forms, Qt layouts, and Qt painting/model-view facilities before introducing custom frameworks or unusual abstractions.
- For data presentation, prefer Qt's model/view widgets when the UI is table-, list-, or tree-oriented.
- Reuse existing project visual patterns unless the user explicitly asks for a redesign.
- Keep operator-facing UI practical: clear hierarchy, stable layout, readable labels, and predictable interaction matter more than decorative styling.
- Avoid introducing QML, Qt Quick, web-based UI shells, or non-Qt desktop UI frameworks unless the user explicitly requests them.
- For visual rendering inside this project, prefer Qt-native drawing paths first, then existing project dependencies already in use.

## Third-Party Library Policy

- Default to Qt-native capabilities first.
- A small third-party library may be introduced only when Qt does not provide a reasonable solution or when the project already depends on that library family and reuse is clearly beneficial.
- Any newly introduced third-party dependency must:
  - have a clear, project-specific reason
  - be isolated behind narrow integration points where practical
  - avoid forcing wide architectural changes across the application
  - preserve successful `qmake`-based builds in the current environment
- Do not replace working Qt-native components with third-party alternatives merely for style or trend reasons.

## Project-Specific Constraints For This Radar Display Application

- Prioritize display stability, operator readability, and predictable interaction over visual novelty.
- Keep radar communication, data preparation, and display rendering responsibilities separated as much as the current code structure reasonably allows.
- Do not block the display thread with networking, file I/O, or heavy processing.
- Be conservative with repaint frequency and rendering cost. Favor smooth, understandable updates over excessive redraw complexity.
- Maintain consistent domain units and naming for concepts such as azimuth, range, scan mode, target, and configuration parameters.
- When changing plotting or radar display behavior, preserve existing operator workflows unless the user explicitly asks for behavioral change.
- Parameter/configuration changes should have clear defaults, deterministic load behavior, and minimal surprise on startup.
- For display widgets and scan views, prefer incremental improvements over wholesale rewrites.

## File And Change Hygiene

- Keep edits focused on the requested task. Do not perform unrelated repo-wide cleanup.
- Follow existing file organization and naming unless there is a strong local reason to improve it.
- Prefer small, reviewable changes over broad restructuring.
- Do not rename core project files, UI forms, or the main `.pro` file without explicit user approval.
- If a change affects build layout, thread lifecycle, rendering behavior, or configuration loading, mention that impact clearly in the final handoff.

## Verification Expectations

- Before claiming success on code changes, verify with the most relevant available checks for this repository.
- For build-related work, prefer validating through the existing `qmake` project flow.
- If a full build cannot be run, state that explicitly and avoid implying that the project is confirmed working.
- Do not claim Qt or UI best-practice compliance unless the resulting change actually matches the constraints in this file.

## Decision Defaults For Agents

- Choose the smallest change that keeps the project buildable and maintainable.
- Prefer compatibility over novelty.
- Prefer Qt-native solutions over custom or external solutions.
- Prefer localized fixes over architectural churn.
