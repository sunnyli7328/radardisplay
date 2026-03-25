# Track Polish And Card Fixes Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Fix the interactive track demo so info cards follow moving tracks correctly in both B-scan and P-scan, disappear cleanly on exit, tracks move more realistically, trails render as smooth curves, and the UI layout feels polished and presentation-safe.

**Architecture:** Keep the current shared track model/provider approach, but add a lightweight visual-state layer for card anchoring and curve generation. Separate motion generation, curve interpolation, and info-card placement so both views can share consistent behavior instead of recalculating their own ad hoc positions. Use focused helper files rather than expanding `mainwindow.cpp` and `polarscanwidget.cpp` with more mixed responsibilities.

**Tech Stack:** Qt Widgets, qmake, C++17, QCustomPlot, custom `PolarScanWidget`, Qt Test, `QPainterPath`, `QScreen`, `QRect`, `QPointer`.

---

## File Structure

**Create**
- `D:/Workspace/Company/Tower/radardisplay/trackcardplacement.h`
  Pure helper for placing the floating info card relative to the current track position and safe UI bounds.
- `D:/Workspace/Company/Tower/radardisplay/trackcardplacement.cpp`
  Placement strategy implementation with edge-avoidance and safety-zone fallback.
- `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.h`
  Pure helper for turning raw history points into smooth drawable curve points.
- `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.cpp`
  Lightweight interpolation implementation.
- `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.cpp`
  Qt Test cases for placement and smoothing helper behavior.
- `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.pro`
  Standalone Qt Test project for the new polish helpers.

**Modify**
- `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.h`
  Expose a more realistic motion profile contract if needed.
- `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.cpp`
  Replace simplistic drift motion with realistic smooth motion templates.
- `D:/Workspace/Company/Tower/radardisplay/trackinfocard.h`
  Add safer show/hide/update lifecycle API if needed.
- `D:/Workspace/Company/Tower/radardisplay/trackinfocard.cpp`
  Improve sizing, layout, and cleanup behavior.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
  Add card-follow orchestration, shutdown cleanup, and shared visual-state helpers.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
  Update card follow logic, B-scan anchor updates, exit cleanup, and UI spacing polish.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
  Fix layout overflow, spacing, and unsafe density in the side panel.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
  Expose current selected track screen anchor or callback support if needed.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
  Make P-scan update info-card anchor continuously and render smoothed track curves.
- `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
  Update verification steps for card following, safety-zone fallback, smooth curves, and layout polish.
- `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
  Register the new helper files if added to the main app target.

**Leave Alone Unless Blocked**
- `D:/Workspace/Company/Tower/radardisplay/radarcommunicationmodule.*`
  Still out of scope for this polish round.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.*`
  Only touch if a spacing bug in the dialog is visible and worth fixing.

## Design Notes

- **Info card follow behavior:** card follows the track’s current screen position by default. If the ideal card rectangle would overflow or heavily interfere, snap it into a safe zone while still showing the selected target’s current values.
- **P-scan parity:** both views must update the same selected track and the same floating card, not separate implementations.
- **Exit cleanup:** the info card must always be parent-owned and hidden during shutdown before the main window exits.
- **Movement realism:** demo motion should use bounded turn rates, stable speeds, and continuous movement rather than per-frame jitter.
- **Smooth curves:** render interpolated curves from raw track history, but keep the algorithm light enough for Qt Widgets.
- **UI polish:** maintain the radar-console aesthetic, but improve spacing, button grouping, and clipping issues instead of redesigning the whole window.

### Task 1: Add Failing Tests For Card Placement And Curve Smoothing

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.pro`
- Create: `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.cpp`
- Test: `D:/Workspace/Company/Tower/radardisplay/trackcardplacement.h`
- Test: `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.h`

- [ ] **Step 1: Write the first failing placement test**

Example:

```cpp
void TrackPolishTests::movesCardIntoSafeZoneWhenAnchorWouldOverflow()
{
    const QRect viewport(0, 0, 800, 600);
    const QSize cardSize(220, 140);
    const QPoint trackPoint(780, 580);

    const QRect result = placeInfoCard(trackPoint, cardSize, viewport, QMargins(24, 24, 24, 24));

    QVERIFY(viewport.contains(result));
}
```

- [ ] **Step 2: Write the first failing smoothing test**

Example:

```cpp
void TrackPolishTests::buildsMoreThanRawHistoryPointsForSmoothCurve()
{
    QVector<QPointF> raw = {{0,0}, {10,8}, {18,14}, {26,19}};
    const auto curve = buildSmoothTrackCurve(raw);
    QVERIFY(curve.size() > raw.size());
}
```

- [ ] **Step 3: Run the test project to verify it fails**

Run:

```powershell
$env:PATH='D:\Software\Devtools\Qt\Tools\mingw1310_64\bin;D:\Software\Devtools\Qt\6.10.1\mingw_64\bin;' + $env:PATH
Push-Location tests
qmake trackpolish_tests.pro
& 'D:\Software\Devtools\Qt\Tools\mingw1310_64\bin\mingw32-make.exe' -j4
Pop-Location
```

Expected: fail because placement and curve helpers do not exist yet.

- [ ] **Step 4: Commit the failing tests only if your workflow supports red commits**

If not, keep working tree red and proceed immediately.

### Task 2: Implement Pure Helpers For Safe Card Placement And Smooth Curves

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/trackcardplacement.h`
- Create: `D:/Workspace/Company/Tower/radardisplay/trackcardplacement.cpp`
- Create: `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.h`
- Create: `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/tests/trackpolish_tests.pro`

- [ ] **Step 1: Implement minimal placement helper**

Suggested API:

```cpp
QRect placeInfoCard(const QPoint &anchor,
                    const QSize &cardSize,
                    const QRect &viewport,
                    const QMargins &safeMargins);
```

Behavior:
- default offset near the track
- if overflow would occur, shift horizontally/vertically
- if still unsafe, place inside the nearest safe-zone rectangle

- [ ] **Step 2: Implement minimal curve helper**

Suggested API:

```cpp
QVector<QPointF> buildSmoothTrackCurve(const QVector<QPointF> &rawPoints);
```

Behavior:
- return raw points for too-short histories
- otherwise produce interpolated points
- keep output bounded so drawing cost stays predictable

- [ ] **Step 3: Re-run tests and verify they pass**

Run:

```powershell
Push-Location tests
& .\release\trackpolish_tests.exe -txt
Pop-Location
```

Expected: all placement and smoothing tests pass.

- [ ] **Step 4: Commit**

```bash
git add trackcardplacement.h trackcardplacement.cpp trackcurveutils.h trackcurveutils.cpp tests/trackpolish_tests.cpp tests/trackpolish_tests.pro
git commit -m "test: add card placement and curve smoothing coverage"
```

### Task 3: Fix The Floating Info Card Lifecycle And Follow Behavior

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/trackinfocard.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/trackinfocard.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing checklist entry in `docs/demo-checklist.md`**

Add:

```md
- info card follows selected track over time
- card snaps into a safe position when near edges
- card never remains visible after app exit
```

- [ ] **Step 2: Add the missing orchestration hooks**

Suggested additions:

```cpp
QPoint computeSelectedTrackAnchor() const;
void refreshTrackInfoCard();
void shutdownFloatingUi();
```

- [ ] **Step 3: Implement follow-on-refresh**

Behavior:
- each timer tick recomputes current screen anchor of selected track
- placement helper determines final card rectangle
- card content refreshes and moves every update

- [ ] **Step 4: Implement exit cleanup**

In window shutdown/destructor:
- stop timer
- hide card
- ensure no floating top-level UI remains visible

- [ ] **Step 5: Build and smoke verify**

Expected:
- app launches
- selecting a track no longer leaves the card frozen in place
- process exit removes the card

- [ ] **Step 6: Commit**

```bash
git add trackinfocard.h trackinfocard.cpp mainwindow.h mainwindow.cpp docs/demo-checklist.md
git commit -m "fix: make track info card follow and clean up correctly"
```

### Task 4: Make P-Scan Use The Same Card-Follow Rules As B-Scan

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing behavior**

Add:

```md
- P-scan shows the info card for selected tracks
- P-scan card follows the current track position
- P-scan card uses safe-zone fallback near edges
```

- [ ] **Step 2: Add an explicit screen-anchor API**

Suggested shape:

```cpp
QPointF trackToWidgetPoint(int trackId) const;
```

or emit enough data from `PolarScanWidget` so `MainWindow` can compute placement uniformly.

- [ ] **Step 3: Use the same selection path**

Do not let P-scan own a separate card or separate placement logic. It should only provide the live anchor for the selected track.

- [ ] **Step 4: Manual verify**

Expected:
- selecting in P-scan opens the card
- card follows the moving target
- card moves into safe placement when near the viewport edge

- [ ] **Step 5: Commit**

```bash
git add polarscanwidget.h polarscanwidget.cpp mainwindow.cpp docs/demo-checklist.md
git commit -m "fix: align p-scan info card behavior with b-scan"
```

### Task 5: Improve Demo Motion Realism

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/tests/tracklogic_tests.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/tests/tracklogic_tests.pro`

- [ ] **Step 1: Write a failing motion-quality test**

Example:

```cpp
void TrackLogicTests::keepsTurnRateWithinExpectedBounds()
{
    DemoTrackProvider provider;
    auto tracks = provider.buildInitialTracks();
    auto updated = provider.advance(tracks, 160);

    QVERIFY(qAbs(updated[0].headingDeg - tracks[0].headingDeg) < 8.0);
}
```

- [ ] **Step 2: Run tests and watch the new case fail if current motion is too abrupt**

- [ ] **Step 3: Refine the motion profile**

Behavior goals:
- lower per-frame heading jitter
- maintain stable speed per track type
- use gradual turn-rate changes
- keep movement continuous and believable

- [ ] **Step 4: Re-run logic tests**

Expected: motion-related assertions pass.

- [ ] **Step 5: Commit**

```bash
git add demotrackprovider.h demotrackprovider.cpp tests/tracklogic_tests.cpp tests/tracklogic_tests.pro
git commit -m "feat: make demo track motion more realistic"
```

### Task 6: Replace Straight Track Segments With Smooth Curves In Both Views

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/trackcurveutils.cpp`

- [ ] **Step 1: Write the failing checklist entry**

Add:

```md
- B-scan track trails are visually smooth
- P-scan track trails are visually smooth
```

- [ ] **Step 2: Replace raw history-line rendering with curve helper output**

For B-scan:
- convert history into display points
- pass through `buildSmoothTrackCurve`
- render the resulting curve

For P-scan:
- build smooth logical points before drawing the path

- [ ] **Step 3: Keep drawing cost bounded**

Enforce:
- max history size
- max interpolated sample count per track

- [ ] **Step 4: Build and manual verify**

Expected:
- no obvious jagged polyline look
- no visible frame hitch from excessive smoothing

- [ ] **Step 5: Commit**

```bash
git add mainwindow.cpp polarscanwidget.cpp trackcurveutils.h trackcurveutils.cpp docs/demo-checklist.md
git commit -m "style: smooth track trails in both views"
```

### Task 7: Polish Layout, Spacing, And Button Safety

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/trackinfocard.cpp`

- [ ] **Step 1: Write the UI-fit checklist**

Add:

```md
- no button text clipping
- no group overlap or crowding
- consistent spacing between stacked right-side panels
- info card does not obscure key content more than necessary
```

- [ ] **Step 2: Apply bounded UI polish**

Keep the existing radar-console visual direction, but fix:
- layout stretch balance
- control spacing
- group box padding
- button widths/heights
- card padding and typography hierarchy

- [ ] **Step 3: Run a manual screen-size check**

Verify on the demo resolution:
- no out-of-bounds buttons
- no visual collision in the right panel
- better whitespace rhythm

- [ ] **Step 4: Commit**

```bash
git add mainwindow.ui mainwindow.cpp trackinfocard.cpp docs/demo-checklist.md
git commit -m "style: refine radar console layout and spacing"
```

### Task 8: Final Verification And Branch Completion Prep

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
- Modify: `D:/Workspace/Company/Tower/radardisplay/.gitignore` (only if test build artifacts need more ignores)

- [ ] **Step 1: Run pure logic tests**

Run:

```powershell
Push-Location tests
.\release\tracklogic_tests.exe -txt
.\release\trackpolish_tests.exe -txt
Pop-Location
```

Expected: all tests pass, 0 failed.

- [ ] **Step 2: Run fresh app build**

Run:

```powershell
$env:PATH='D:\Software\Devtools\Qt\Tools\mingw1310_64\bin;D:\Software\Devtools\Qt\6.10.1\mingw_64\bin;' + $env:PATH
qmake TowerDisplay_01.pro
& 'D:\Software\Devtools\Qt\Tools\mingw1310_64\bin\mingw32-make.exe' -j4
```

Expected: build succeeds.

- [ ] **Step 3: Run smoke launch**

Expected:
- app stays running
- no orphaned card on exit

- [ ] **Step 4: Update the verification record**

Record:
- test totals
- build result
- smoke-launch result
- any remaining manual-only checks

- [ ] **Step 5: Commit**

```bash
git add docs/demo-checklist.md .gitignore
git commit -m "docs: finalize track polish verification"
```

## Notes For Execution

- Do not build a second persistent side panel for target info; the floating card remains the primary interaction surface.
- Keep placement logic pure and testable, instead of burying it inside widget paint code.
- Realistic motion should mean smooth and believable, not random; avoid adding noise that makes the demo look unstable.
- UI polish should preserve the current visual language, not introduce a totally new theme.
- Prefer testable helpers for geometry and curve logic over trying to unit test heavy widget internals directly.

## Review Handoff

- This plan addresses the currently reported defects:
  1. Card does not follow the moving track
  2. P-scan does not show the info card
  3. Card remains after app exit
  4. Simulation does not feel realistic
  5. Track line should be smooth
  6. UI spacing/clipping needs polish
