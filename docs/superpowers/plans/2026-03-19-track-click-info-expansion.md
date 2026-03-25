# Track Click Info Expansion Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Upgrade the radar demo from static targets to interactive tracks that can be clicked in both B-scan and P-scan views to show live target information in a floating info card, while also improving control, data simulation, and engineering support around that interaction loop.

**Architecture:** Introduce a shared in-memory track model and scene-selection state owned by `MainWindow`, feed both B-scan and P-scan from the same simulated track provider, and route click-hit results back into a common floating info-card mechanism. Keep the current Qt Widgets structure, but extract the new track/data responsibilities into focused helper types so rendering, simulation, and interaction do not stay tangled inside one file.

**Tech Stack:** Qt Widgets, qmake, C++17, QCustomPlot, custom `PolarScanWidget`, `QTimer`, `QVector`, `QTableWidget`, optional Qt Test for pure logic helpers.

---

## File Structure

**Create**
- `D:/Workspace/Company/Tower/radardisplay/trackmodel.h`
  Shared structs for track history points, live target snapshot, and selection payload.
- `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.h`
  Timer-driven or tick-driven provider API that updates simulated tracks.
- `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.cpp`
  Deterministic demo track generation and per-tick state updates.
- `D:/Workspace/Company/Tower/radardisplay/trackinfocard.h`
  Lightweight floating info card widget API.
- `D:/Workspace/Company/Tower/radardisplay/trackinfocard.cpp`
  Floating card rendering and content refresh logic.
- `D:/Workspace/Company/Tower/radardisplay/tests/demotrackprovider_test.cpp`
  Logic verification for deterministic updates and history growth.
- `D:/Workspace/Company/Tower/radardisplay/tests/trackselection_test.cpp`
  Logic verification for hit-selection priority and empty-click clearing.

**Modify**
- `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
  Register new sources/headers/tests if the repo supports them.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
  Add shared track state, timers, selection state, and orchestration slots.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
  Own provider lifecycle, B-scan rendering, selection handling, track-table sync, and info-card coordination.
- `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
  Small control adjustments only if the control area needs new demo actions.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
  Add track rendering input API, hit-test API, and selection state input.
- `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
  Render track history + current point + selected highlight; return click-hit results.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.cpp`
  Expand settings only if track refresh rate / history length / display toggles are exposed.
- `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.h`
  Add matching dialog API only if needed.
- `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
  Extend manual verification for track clicking, info card behavior, and dual-view consistency.

**Leave Alone Unless Blocked**
- `D:/Workspace/Company/Tower/radardisplay/radarcommunicationmodule.cpp`
  Do not expand to real radar parsing in this cycle.
- `D:/Workspace/Company/Tower/radardisplay/slotphase.*`
  Still unrelated to this feature set.

## Decomposition Notes

- `trackmodel.h` should be pure data, with no UI dependencies.
- `demotrackprovider.*` should generate/update tracks but never know about widgets.
- `trackinfocard.*` should show data but never decide which track is selected.
- `MainWindow` is the orchestrator: owns current tracks, current selected track id, and dispatches updates into the two views plus the table/card.
- `PolarScanWidget` should be given data to render and expose hit-test results, not own the canonical track state.
- B-scan hit-testing can stay in `MainWindow` initially because it is already tied to QCustomPlot there.

### Task 1: Introduce Shared Track Data Structures

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/trackmodel.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`

- [ ] **Step 1: Write the failing compile target by referencing the new header**

Add the planned include to one existing file first:

```cpp
#include "trackmodel.h"
```

Expected: build fails until the header exists.

- [ ] **Step 2: Run build to verify it fails**

Run:

```powershell
qmake TowerDisplay_01.pro
$env:PATH='D:\Software\Devtools\Qt\Tools\mingw1310_64\bin;D:\Software\Devtools\Qt\6.10.1\mingw_64\bin;' + $env:PATH
& 'D:\Software\Devtools\Qt\Tools\mingw1310_64\bin\mingw32-make.exe' -j4
```

Expected: fail with missing `trackmodel.h`.

- [ ] **Step 3: Create the minimal shared structs**

Implement:

```cpp
struct TrackPoint {
    double azimuthDeg;
    double distanceM;
    qint64 timestampMs;
};

struct TargetSnapshot {
    int trackId;
    QString label;
    QString type;
    double azimuthDeg;
    double distanceM;
    double speedMps;
    double headingDeg;
    qint64 timestampMs;
    QVector<TrackPoint> history;
};

struct TrackSelectionState {
    int selectedTrackId = -1;
    QPoint globalAnchor;
    bool cardVisible = false;
};
```

- [ ] **Step 4: Register the file in the project**

Add `trackmodel.h` to `HEADERS +=` in `TowerDisplay_01.pro`.

- [ ] **Step 5: Re-run build**

Run the same build command.

Expected: compile succeeds again.

- [ ] **Step 6: Commit**

```bash
git add trackmodel.h TowerDisplay_01.pro
git commit -m "feat: add shared track data model"
```

### Task 2: Build The Deterministic Demo Track Provider

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.h`
- Create: `D:/Workspace/Company/Tower/radardisplay/demotrackprovider.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
- Test: `D:/Workspace/Company/Tower/radardisplay/tests/demotrackprovider_test.cpp`

- [ ] **Step 1: Write the failing provider test**

Example:

```cpp
void DemoTrackProviderTest::updatesTracksDeterministically()
{
    DemoTrackProvider provider;
    const auto first = provider.buildInitialTracks();
    const auto second = provider.advance(first, 100);

    QCOMPARE(first.size(), 4);
    QVERIFY(second[0].history.size() > first[0].history.size());
}
```

- [ ] **Step 2: Run the test/build and verify it fails**

Run:

```powershell
qmake TowerDisplay_01.pro
$env:PATH='D:\Software\Devtools\Qt\Tools\mingw1310_64\bin;D:\Software\Devtools\Qt\6.10.1\mingw_64\bin;' + $env:PATH
& 'D:\Software\Devtools\Qt\Tools\mingw1310_64\bin\mingw32-make.exe' -j4
```

Expected: test or compile fails because provider/test is not implemented.

- [ ] **Step 3: Implement a focused provider API**

Suggested shape:

```cpp
class DemoTrackProvider
{
public:
    QVector<TargetSnapshot> buildInitialTracks() const;
    QVector<TargetSnapshot> advance(const QVector<TargetSnapshot> &current, int deltaMs) const;
};
```

Behavior:
- 4 to 8 tracks max
- deterministic movement
- bounded history length
- per-track speed/heading updates

- [ ] **Step 4: Add test coverage for history clipping**

Add one more case:

```cpp
QVERIFY(updated[0].history.size() <= 60);
```

- [ ] **Step 5: Re-run build/tests**

Expected: provider compiles and tests pass.

- [ ] **Step 6: Commit**

```bash
git add demotrackprovider.h demotrackprovider.cpp tests/demotrackprovider_test.cpp TowerDisplay_01.pro
git commit -m "feat: add deterministic demo track provider"
```

### Task 3: Wire Shared Track State Into Main Window

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing integration checklist in code comments or `docs/demo-checklist.md`**

Add expected behaviors:

```md
- main window owns current track list
- provider advances tracks on timer
- track table updates every refresh
- switching views keeps the same selected track
```

- [ ] **Step 2: Add the compile-only skeleton**

Add members:

```cpp
QTimer *demoRefreshTimer_ = nullptr;
QVector<TargetSnapshot> tracks_;
TrackSelectionState selectionState_;
std::unique_ptr<DemoTrackProvider> demoTrackProvider_;
```

Add slots:

```cpp
void initializeDemoTracks();
void refreshDemoTracks();
void refreshTrackTable();
void selectTrack(int trackId, const QPoint &globalAnchor);
void clearTrackSelection();
```

- [ ] **Step 3: Build to verify the skeleton is wired**

Expected: compile passes with no missing symbols.

- [ ] **Step 4: Implement timer-driven refresh**

Behavior:
- initialize tracks once on startup
- use `QTimer` at 100-200 ms interval
- provider advances track data
- refresh table + both views
- if selected track still exists, keep selection active

- [ ] **Step 5: Build and smoke run**

Run:

```powershell
$exe='D:\Workspace\Company\Tower\radardisplay\release\TowerDisplay_01.exe'
```

Expected:
- app launches
- target list changes over time
- no startup crash

- [ ] **Step 6: Commit**

```bash
git add mainwindow.h mainwindow.cpp
git commit -m "feat: wire shared track state into main window"
```

### Task 4: Replace Static Target Rows With Live Track Rows

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui` (only if headers or labels need to change)

- [ ] **Step 1: Write the failing behavior**

Expected table columns:

```md
- Track ID
- Type
- Azimuth
- Distance
- Speed
- Heading
- Status
```

- [ ] **Step 2: Implement dynamic row updates**

Update the table on each timer tick from `tracks_`.

Suggested code shape:

```cpp
void MainWindow::refreshTrackTable()
{
    ui->mbtrackList->setRowCount(tracks_.size());
    // fill rows from tracks_
}
```

- [ ] **Step 3: Add selection linkage**

When a track is selected in either view:
- highlight its row in the table
- scroll to it if needed

- [ ] **Step 4: Manual verify**

Expected:
- rows update over time
- selected track is obvious
- table is never empty in demo mode

- [ ] **Step 5: Commit**

```bash
git add mainwindow.cpp mainwindow.ui
git commit -m "feat: show live tracks in target table"
```

### Task 5: Render Interactive Tracks In B-Scan

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing behavior**

Add to checklist:

```md
- B-scan shows track history lines
- current track position is highlighted
- clicking a track selects the nearest one
- clicking empty space clears selection
```

- [ ] **Step 2: Add a B-scan render helper**

Suggested API:

```cpp
void renderBScanTracks();
int hitTestBScanTrack(const QPoint &plotPos) const;
```

- [ ] **Step 3: Implement minimal rendering**

Approach:
- clear previous demo items
- draw history as polylines or graphs
- draw current point markers
- use a special pen/brush for the selected track

- [ ] **Step 4: Implement hit testing**

Behavior:
- convert track current positions to screen coordinates
- choose nearest within a pixel threshold
- select the closest if multiple overlap

- [ ] **Step 5: Connect click behavior**

Attach to the QCustomPlot click or mouse release event:

```cpp
connect(ui->customPlotB, &QCustomPlot::mousePress, ...);
```

- [ ] **Step 6: Manual verify**

Expected:
- visible B-scan tracks
- click opens selection
- selection follows the moving track

- [ ] **Step 7: Commit**

```bash
git add mainwindow.h mainwindow.cpp
git commit -m "feat: render and select tracks in b-scan"
```

### Task 6: Render Interactive Tracks In P-Scan

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/polarscanwidget.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing behavior**

Checklist:

```md
- P-scan shows history trails
- selected track is highlighted distinctly
- clicking a track returns the correct track id
```

- [ ] **Step 2: Add view input/output API**

Suggested shape:

```cpp
void setTracks(const QVector<TargetSnapshot> &tracks);
void setSelectedTrackId(int trackId);
int hitTestTrack(const QPoint &widgetPos) const;
```

- [ ] **Step 3: Implement rendering**

Draw:
- history polyline
- current marker
- selected halo or accent ring

- [ ] **Step 4: Implement click handling**

Either:
- emit `trackClicked(int trackId, QPoint globalPos)` from `PolarScanWidget`

or
- expose `hitTestTrack()` and keep the click glue in `MainWindow`

Recommendation: emit a signal from the widget.

- [ ] **Step 5: Manual verify**

Expected:
- same selected track id stays active when switching from B to P
- card anchor follows the click point in P-scan

- [ ] **Step 6: Commit**

```bash
git add polarscanwidget.h polarscanwidget.cpp mainwindow.cpp
git commit -m "feat: render and select tracks in p-scan"
```

### Task 7: Add Floating Real-Time Track Info Card

**Files:**
- Create: `D:/Workspace/Company/Tower/radardisplay/trackinfocard.h`
- Create: `D:/Workspace/Company/Tower/radardisplay/trackinfocard.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`

- [ ] **Step 1: Write the failing behavior**

Checklist:

```md
- clicking a track shows a floating card near the click
- card shows live values for the selected track
- clicking a different track switches card content
- clicking blank space hides the card
```

- [ ] **Step 2: Add the widget shell**

Suggested API:

```cpp
class TrackInfoCard : public QFrame
{
    Q_OBJECT
public:
    void setTrack(const TargetSnapshot &track);
    void showAtGlobalPos(const QPoint &pos);
};
```

- [ ] **Step 3: Implement a compact card layout**

Show:
- track id / label
- type
- azimuth
- distance
- speed
- heading
- last update time

Use a strong visual style consistent with the demo console aesthetic.

- [ ] **Step 4: Hook it to shared selection state**

In `MainWindow`:
- on select -> update `selectionState_`, update card, show card
- on refresh -> if selected track still exists, refresh card content
- on clear -> hide card

- [ ] **Step 5: Manual verify**

Expected:
- card appears near click point
- values update live as track moves
- switching views does not lose the selected track

- [ ] **Step 6: Commit**

```bash
git add trackinfocard.h trackinfocard.cpp mainwindow.h mainwindow.cpp TowerDisplay_01.pro
git commit -m "feat: show floating real-time track info card"
```

### Task 8: Expand Control Capabilities Around The Track Demo

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.ui`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/mainwindow.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.h`
- Modify: `D:/Workspace/Company/Tower/radardisplay/parametersetdlg.cpp`

- [ ] **Step 1: Write the scope-limited control list**

Keep only the controls needed for the demo:

```md
- start/pause track simulation
- reset simulation
- clear current selection
- optional history length / refresh interval setting
```

- [ ] **Step 2: Add the smallest possible UI surface**

Prefer reusing existing buttons before adding many new ones.

Example:
- `workmodeBtn` -> start/pause simulation
- `configBtn` -> open expanded demo settings

- [ ] **Step 3: Implement the control actions**

Add slots:

```cpp
void toggleSimulation();
void resetSimulation();
void clearTrackSelection();
```

- [ ] **Step 4: Manual verify**

Expected:
- pausing freezes tracks and keeps current card visible
- reset returns tracks to initial positions
- clear selection hides the info card

- [ ] **Step 5: Commit**

```bash
git add mainwindow.ui mainwindow.h mainwindow.cpp parametersetdlg.h parametersetdlg.cpp
git commit -m "feat: add track demo controls"
```

### Task 9: Tighten Engineering Support For The Expanded Demo

**Files:**
- Modify: `D:/Workspace/Company/Tower/radardisplay/.gitignore`
- Modify: `D:/Workspace/Company/Tower/radardisplay/docs/demo-checklist.md`
- Test: `D:/Workspace/Company/Tower/radardisplay/tests/demotrackprovider_test.cpp`
- Test: `D:/Workspace/Company/Tower/radardisplay/tests/trackselection_test.cpp`
- Modify: `D:/Workspace/Company/Tower/radardisplay/TowerDisplay_01.pro`

- [ ] **Step 1: Add or finish lightweight tests**

Verify:
- deterministic provider updates
- max history length
- nearest-hit selection logic
- clearing selection on empty click

- [ ] **Step 2: Add helper extraction if needed**

If hit testing is buried in widget code, extract a small pure helper so the selection logic can be tested without UI.

- [ ] **Step 3: Refresh the operator checklist**

Update `docs/demo-checklist.md` to cover:
- B and P click selection
- info card live updates
- selection persistence across view changes
- pause/reset/clear interactions

- [ ] **Step 4: Full build verification**

Run:

```powershell
qmake TowerDisplay_01.pro
$env:PATH='D:\Software\Devtools\Qt\Tools\mingw1310_64\bin;D:\Software\Devtools\Qt\6.10.1\mingw_64\bin;' + $env:PATH
& 'D:\Software\Devtools\Qt\Tools\mingw1310_64\bin\mingw32-make.exe' -j4
```

Expected: full project builds cleanly.

- [ ] **Step 5: Final smoke verification**

Run the binary and verify:
- dual-view tracks render
- clicking in both views opens the card
- info card follows live data
- no immediate crash on startup

- [ ] **Step 6: Commit**

```bash
git add .gitignore docs/demo-checklist.md tests/demotrackprovider_test.cpp tests/trackselection_test.cpp TowerDisplay_01.pro
git commit -m "test: cover interactive track demo flow"
```

## Notes For Execution

- Do not reintroduce static target-only demo behavior once the track provider exists; the track model should become the only demo source of truth.
- Keep history lengths modest so the Qt Widgets rendering cost stays under control during live demos.
- Prefer extracting small helper functions/classes over making `mainwindow.cpp` or `polarscanwidget.cpp` even larger than they already are.
- The floating info card is the primary information surface; do not add a secondary right-side persistent panel in this cycle.
- Real radar integration stays out of scope; any data-layer work in this plan is strictly for a deterministic demo loop.

## Review Handoff

- Spec basis: conversationally approved design in this session
- Plan output path: `docs/superpowers/plans/2026-03-19-track-click-info-expansion.md`
- Recommended execution mode: Subagent-driven if available; otherwise inline via `executing-plans`
