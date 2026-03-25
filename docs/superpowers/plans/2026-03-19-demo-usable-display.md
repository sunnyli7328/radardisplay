# Demo Usable Display Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Make the Qt radar display project demo-ready by smoothing B/P display behavior, parameter setting, screen state transitions, and presentation polish so the app can be used reliably in a report or live demo.

**Architecture:** Keep the existing Qt Widgets + `QMainWindow` structure, but tighten the demo path around a small set of stable flows: app launch, B/P view switching, parameter editing, visual reset, and optional fake/demo data refresh. Prefer extracting small view-state helpers from `MainWindow` rather than large refactors. Avoid touching real protocol parsing unless it is strictly needed for the demo story.

**Tech Stack:** Qt Widgets, qmake, C++17, QCustomPlot, custom `PolarScanWidget`, QSettings via `AppConfig`, optional Qt Test for small non-UI logic.

---

## File Structure

**Core files already in play**
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
  Owns startup flow, B/P initialization, view switching, config dialog launching, and right-click/reset behavior.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
  Declares the window state and the next batch of demo-oriented slots/helpers.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
  Holds the primary presentation surface, system buttons, stacked display area, and track table.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.cpp`
  Owns the B-range configuration dialog behavior.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.h`
  Declares parameter dialog interface and update signals.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdialog.ui`
  UI layout for the parameter dialog.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
  Owns P-scan drawing, zoom, pan, and context menu behavior.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
  Declares reusable P-scan view operations.
- `D:/Workspace/Company/Tower/radardisplay/appconfig.cpp`
  Stores demo defaults and persisted configuration behavior.
- `D:/Workspace/Company/Tower/radardisplay/appconfig.h`
  Declares configuration fields used by the demo path.

**Likely new files**
- `D:/Workspace/Company/Tower/radardisplay/demodatahelper.h`
  Small helper for generating deterministic demo targets/range markers if the demo needs visible content without live radar input.
- `D:/Workspace/Company/Tower/radardisplay/demodatahelper.cpp`
  Implementation for deterministic mock/demo data generation.
- `D:/Workspace/Company/Tower/radardisplay/tests/demodatahelper_test.cpp`
  Qt Test coverage for demo data helper output and display-state rules.
- `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
  Operator-facing smoke checklist for the actual report/demo run.

**Files to leave alone unless blocked**
- `D:/Workspace/Company/Tower/radardisplay/radarcommunicationmodule.cpp`
  Keep current UDP path intact; only touch if a demo-status indicator must reflect bind success/failure.
- `D:/Workspace/Company/Tower/radardisplay/slotphase.cpp`
  New but currently unused; do not expand unless the demo script explicitly needs it.
- `D:/Workspace/Company/Tower/radardisplay/radardisplaywidget.cpp`
  Legacy direction; do not revive during this demo-focused cycle.

### Task 1: Lock The Demo Scope And Baseline

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/docs/superpowers/plans/2026-03-19-demo-usable-display.md`
- Create: `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`

- [ ] **Step 1: Write the baseline demo script**

Document a 3-5 minute operator flow in `docs/demo-checklist.md`:

```md
# Demo Checklist

1. Launch the app.
2. Confirm default screen opens without errors.
3. Switch between B display and P display.
4. Open parameter dialog and adjust azimuth/range.
5. Reset the display state.
6. Show at least one visible target or demo marker.
7. Exit and relaunch to confirm expected persistence behavior.
```

- [ ] **Step 2: Run the current app and note failures against the checklist**

Run from the build output that already exists, for example:

```powershell
./release/TowerDisplay_01.exe
```

Expected: app launches, but some demo steps are incomplete or visually rough. Record exact friction points in `docs/demo-checklist.md`.

- [ ] **Step 3: Freeze what “demo-ready” means**

Add acceptance criteria to `docs/demo-checklist.md`:

```md
## Acceptance Criteria

- No broken buttons on the main demo path
- B/P switching is predictable
- Parameter edits visibly affect the display
- Reset behavior is obvious and reliable
- UI text and layout are presentation-safe
```

- [ ] **Step 4: Commit**

```bash
git add docs/demo-checklist.md docs/superpowers/plans/2026-03-19-demo-usable-display.md
git commit -m "docs: define demo-usable display scope"
```

### Task 2: Stabilize Main Window View State

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`

- [ ] **Step 1: Write a failing state-transition checklist**

Add checklist cases to `docs/demo-checklist.md` for:

```md
- Launch opens the intended default view
- “显示切换” updates the visible screen and button/state text
- Reset returns the active display to its default viewport
- “工作模式” is either implemented or clearly disabled/hidden
```

- [ ] **Step 2: Run the checklist and verify at least one state issue exists**

Run:

```powershell
./release/TowerDisplay_01.exe
```

Expected: at least one of the following is rough or inconsistent:
- startup view choice
- active mode indication
- reset semantics
- empty “工作模式” button

- [ ] **Step 3: Add minimal view-state helpers to `MainWindow`**

Planned code shape:

```cpp
enum class DisplayView {
    BScan,
    PScan
};

void setActiveDisplay(DisplayView view);
void refreshViewLabels();
void resetActiveDisplay();
```

Implementation notes:
- centralize `stackedWidget` index handling
- avoid direct `1 - currentIdx` flipping in button slot
- update button text or status label to show current display
- handle the unused `workmodeBtn` by disabling it or mapping it to a clear demo-safe action

- [ ] **Step 4: Update UI text and visual affordances**

Adjust `mainwindow.ui` and corresponding code so the operator can tell:
- which view is active
- what “配置” affects
- whether “工作模式” is available in this demo build

- [ ] **Step 5: Build and manually verify the state transitions**

Run:

```powershell
qmake TowerDisplay_01.pro
mingw32-make -j4
./release/TowerDisplay_01.exe
```

Expected:
- launch succeeds
- active display is explicit
- switching is deterministic
- no dead button on the main toolbar

- [ ] **Step 6: Commit**

```bash
git add mainwindow.h mainwindow.cpp mainwindow.ui docs/demo-checklist.md
git commit -m "feat: stabilize main window demo state"
```

### Task 3: Finish The B-Scan Parameter Editing Flow

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/parametersetdialog.ui`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/appconfig.cpp`

- [ ] **Step 1: Write the failing behavior list**

Record expected dialog behavior in `docs/demo-checklist.md`:

```md
- Opening the parameter dialog shows current B-scan values
- Invalid ranges are rejected with clear feedback
- Apply updates the chart immediately
- OK applies and closes
- Cancel leaves the current display unchanged
```

- [ ] **Step 2: Verify current dialog fails at least one requirement**

Run the app and test:
- open config dialog
- check whether current values preload
- enter invalid start/stop combinations

Expected: current values are not preloaded and validation is weak.

- [ ] **Step 3: Add dialog initialization and validation**

Planned code shape:

```cpp
bool validateRanges(int disStart, int disStop, int azStart, int azStop, QString *errorMessage);
void loadCurrentValues();
```

Implementation notes:
- preload from `AppConfig::B_dis_start`, `B_dis_stop`, `B_AZ_start`, `B_AZ_stop`
- reject start >= stop
- reject azimuth outside allowed demo range if needed
- surface errors with `QMessageBox`

- [ ] **Step 4: Make apply semantics explicit in `MainWindow`**

Call `setBValues(...)` before `dlg.exec()` and keep the display refresh path narrow:

```cpp
parameterSetDlg dlg(this);
dlg.setBValues(AppConfig::B_dis_start, AppConfig::B_dis_stop,
               AppConfig::B_AZ_start, AppConfig::B_AZ_stop);
```

- [ ] **Step 5: Verify the B-scan updates visually**

Run:

```powershell
./release/TowerDisplay_01.exe
```

Expected:
- dialog opens with existing values
- invalid input is blocked
- applying new values visibly updates B-scan axes

- [ ] **Step 6: Commit**

```bash
git add parametersetdlg.h parametersetdlg.cpp parametersetdialog.ui mainwindow.cpp appconfig.cpp docs/demo-checklist.md
git commit -m "feat: polish b-scan parameter editing"
```

### Task 4: Polish The P-Scan Interaction Model

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write a failing P-scan interaction checklist**

Add to `docs/demo-checklist.md`:

```md
- Wheel zoom is smooth and bounded
- Right-click reset fully resets zoom and pan
- Labels remain readable while zooming
- The P-scan background/style matches the rest of the app
```

- [ ] **Step 2: Manually verify current rough edges**

Run the app and test wheel zoom, pan, and reset.

Expected: reset may not fully restore offset, and interaction/state boundaries may feel inconsistent.

- [ ] **Step 3: Move global interaction state into the widget instance**

Current anti-pattern to remove:

```cpp
float m_zoomFactor = 1.0f;
QPointF m_viewOffset(0, 0);
float l_scale = 8000.0f;
```

Target direction:

```cpp
private:
    double m_zoomFactor;
    QPointF m_viewOffset;
    double m_logicalScale;
```

Implementation notes:
- avoid file-level globals
- ensure `resetView()` clears both zoom and offset
- keep drawing independent per widget instance

- [ ] **Step 4: Add demo-safe interaction bounds**

Implementation goals:
- clamp zoom to a sensible range
- keep pan bounded or easy to recover from
- make reset available from both context menu and main window reset path

- [ ] **Step 5: Rebuild and manually verify**

Run:

```powershell
qmake TowerDisplay_01.pro
mingw32-make -j4
./release/TowerDisplay_01.exe
```

Expected:
- zoom/pan behave consistently
- reset fully restores the default P-scan view
- text and grid remain presentable in a live demo

- [ ] **Step 6: Commit**

```bash
git add polarscanwidget.h polarscanwidget.cpp mainwindow.cpp docs/demo-checklist.md
git commit -m "feat: polish p-scan demo interactions"
```

### Task 5: Add Deterministic Demo Content

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/demodatahelper.h`
- Create: `D:/Workspace/Company/Tower/radardisplay/demodatahelper.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
- Test: `D:/Workspace/Company/Tower/radardisplay/tests/demodatahelper_test.cpp`

- [ ] **Step 1: Write the failing test for deterministic demo data**

Example Qt Test:

```cpp
void DemoDataHelperTest::returnsStableTargetsForDefaultSeed()
{
    const auto targets = DemoDataHelper::buildDefaultTargets();
    QCOMPARE(targets.size(), 4);
    QCOMPARE(targets[0].id, 1001);
}
```

- [ ] **Step 2: Run the test to verify it fails**

Run:

```powershell
qmake TowerDisplay_01.pro
mingw32-make -j4
```

Expected: fail because helper/test is not wired yet.

- [ ] **Step 3: Implement minimal demo data generator**

Planned code shape:

```cpp
struct DemoTarget {
    int id;
    double azimuthDeg;
    double distanceM;
    QString label;
};

class DemoDataHelper {
public:
    static QVector<DemoTarget> buildDefaultTargets();
};
```

Implementation notes:
- use fixed coordinates for repeatable demos
- populate the target table
- optionally add visible markers or overlays to B/P views without depending on live UDP data

- [ ] **Step 4: Add a demo-mode startup path**

In `MainWindow`, add a small helper such as:

```cpp
void setupDemoData();
void refreshDemoTable();
```

Use it on startup if no live data integration is present.

- [ ] **Step 5: Run tests and manual verification**

Run:

```powershell
./release/TowerDisplay_01.exe
```

Expected:
- track table contains deterministic content
- screens do not feel empty during the demo
- relaunch shows the same content unless intentionally randomized

- [ ] **Step 6: Commit**

```bash
git add demodatahelper.h demodatahelper.cpp tests/demodatahelper_test.cpp mainwindow.h mainwindow.cpp TowerDisplay_01.pro
git commit -m "feat: add deterministic demo content"
```

### Task 6: Surface Status And Error Feedback For The Demo Operator

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/radarcommunicationmodule.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/radarcommunicationmodule.h`

- [ ] **Step 1: Write a failing operator-feedback checklist**

Add to `docs/demo-checklist.md`:

```md
- Operator can tell whether the app is in demo mode or communication mode
- Bind failure is visible on screen
- Invalid parameter changes show a clear message
- No silent failure on the main demo path
```

- [ ] **Step 2: Verify the current app lacks explicit feedback**

Run the app with and without the expected UDP port available.

Expected: operator feedback is minimal or absent.

- [ ] **Step 3: Add a small status strip or label**

Planned code shape:

```cpp
void showStatusMessage(const QString &text, bool isError = false);
void onRadarBindChanged(bool ok, const QString &message);
```

Implementation notes:
- connect `sigBound` to the window
- render success/warning/error with obvious color contrast
- explicitly show “演示模式” when using fake targets

- [ ] **Step 4: Keep the error path non-blocking**

Behavior goals:
- do not crash or hang if UDP bind fails
- remain usable for the demo via fallback content
- message should tell the presenter what happened in plain language

- [ ] **Step 5: Manually verify both states**

Run:

```powershell
./release/TowerDisplay_01.exe
```

Expected:
- communication state is visible
- bind failure does not kill the demo
- operator understands whether the app is showing mock/demo content

- [ ] **Step 6: Commit**

```bash
git add mainwindow.ui mainwindow.h mainwindow.cpp radarcommunicationmodule.h radarcommunicationmodule.cpp docs/demo-checklist.md
git commit -m "feat: add operator-facing demo status feedback"
```

### Task 7: Presentation Polish And Text Cleanup

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/main.cpp`

- [ ] **Step 1: Write the visual polish checklist**

Add to `docs/demo-checklist.md`:

```md
- No obviously broken mojibake or placeholder text on the demo path
- Colors are consistent between B/P displays and shell controls
- Default window size is presentation-safe on the target screen
- Fonts and labels remain readable when projected
```

- [ ] **Step 2: Verify the current presentation problems**

Check:
- garbled comments are irrelevant, but user-facing strings must be clean
- toolbar/button naming consistency
- dark theme contrast
- track table header readability

Expected: at least some user-facing wording and visual consistency needs cleanup.

- [ ] **Step 3: Apply minimal UI polish**

Implementation notes:
- standardize visible text labels in Chinese
- keep the dark theme consistent
- make the active display area visually dominant
- align button captions with demo script wording

- [ ] **Step 4: Smoke-test on a realistic window size**

Run the app at the presentation target size and verify:
- no clipped buttons
- table stays visible
- stacked display area remains prominent

- [ ] **Step 5: Commit**

```bash
git add mainwindow.ui mainwindow.cpp polarscanwidget.cpp main.cpp docs/demo-checklist.md
git commit -m "style: polish demo presentation flow"
```

### Task 8: Final Verification, Packaging, And Handoff

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`

- [ ] **Step 1: Build from a clean-ish state**

Run:

```powershell
qmake TowerDisplay_01.pro
mingw32-make clean
mingw32-make -j4
```

Expected: project compiles successfully for the intended demo binary.

- [ ] **Step 2: Execute the full demo checklist**

Run the final binary and mark each item in `docs/demo-checklist.md` as pass/fail.

Expected pass list:
- launch
- B/P switching
- parameter dialog
- reset behavior
- visible content
- status feedback
- clean exit and relaunch

- [ ] **Step 3: Package the demo artifact**

Prepare a short handoff note in `docs/demo-checklist.md`:

```md
## Demo Run Notes

- Recommended binary:
- Required Qt runtime:
- Recommended screen resolution:
- If UDP bind fails:
- If display looks empty:
```

- [ ] **Step 4: Verify release artifact location**

Check:

```powershell
Get-ChildItem release/TowerDisplay_01.exe
```

Expected: final executable exists at the agreed path.

- [ ] **Step 5: Commit**

```bash
git add docs/demo-checklist.md TowerDisplay_01.pro
git commit -m "docs: finalize demo verification and handoff"
```

## Notes For Execution

- Keep this cycle demo-focused. Do not expand into full radar protocol parsing, historical playback, or large architecture refactors.
- If a step requires real target rendering and the current plotting stack cannot support it quickly, prefer deterministic mock overlays over unfinished live integration.
- Preserve current user changes already present in:
  - `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
  - `D:/Workspace/Company/Tower/radardisplay/slotphase.cpp`
  - `D:/Workspace/Company/Tower/radardisplay/slotphase.h`
  - `D:/Workspace/Company/Tower/radardisplay/slotphase.ui`
- If Qt Test setup is too expensive for this repo, keep the helper logic testable and document a manual-verification fallback in `docs/demo-checklist.md`; do not skip verification entirely.
