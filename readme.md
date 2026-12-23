# Kenny Lee - GeneralVisualTests

## Overview

GeneralVisualTests (General Visual Sandbox) is a C++ test application built on a custom game engine. It provides separate interactive modes for validating sprite sheets, sprite animations, bitmap font layout, tile-based distance fields, procedural noise visualization, free-flight camera controls, and Dear ImGui interface prototypes.

The sandbox isolates engine features into small, independently selectable demonstrations so that developers can inspect rendering, input, coordinate conversions, algorithms, and UI behavior before integrating them into larger game projects.

### Technologies

- C++, custom game engine, Visual Studio 2022, Perforce.
- Custom renderer, camera, input, bitmap font, sprite sheet, sprite animation, and tile heatmap systems.
- Dear ImGui and ImGuiFileDialog for interface and file-dialog prototypes.
- Windows application entry point. Audio is disabled by `ENGINE_DISABLE_AUDIO` in the game build preferences.

### Running the Project

1. Extract the project archive.
2. Navigate to the `Run` folder.
3. Launch `GeneralVisualTests_Release_x64.exe` from that directory.
4. Press `F6` or `F7` to switch test modes. The source defaults to the ImGui mode, with its editor windows hidden initially; press `F1` to display them.

### Building from Source

Open `GeneralVisualTests.sln` in Visual Studio. The project references the custom Engine solution/project in a sibling `Engine` directory; ensure the corresponding engine source and its third-party dependencies are available.

The original README specifies installing the following package using vcpkg:

```powershell
vcpkg install dirent
```

Build the desired x64 configuration and run with the `Run` directory as the working directory so relative asset paths resolve.

**Asset note:** The supplied archive contains the executable and several sprite/font images, but the source also references `Data/Images/MCSpriteSheets.png`, `Data/Fonts/Roboto 400.ttf`, and `Data/Fonts/Roboto Bold 700.ttf`, which are not included. Provide these assets from your development environment before testing the relevant modes. Create `Data/Logs/` before using log export; the save routine does not create the directory.

### Project Structure

| Path | Purpose |
| --- | --- |
| `Code/Game/` | Application, test-mode, player, UI, and hotbar source code |
| `GeneralVisualTests.sln` | Visual Studio solution |
| `Run/GeneralVisualTests_Release_x64.exe` | Included Windows executable |
| `Run/Data/Images/` | Sprite sheets and image assets |
| `Run/Data/Fonts/` | Bitmap and referenced TrueType font resources |
| `Run/Data/Logs/` | Intended destination for exported log files; create if missing |

## Controls

### Global Controls

| Input | Action |
| --- | --- |
| `F6` | Switch to the previous test mode, wrapping at the first mode. |
| `F7` | Switch to the next test mode, wrapping at the last mode. |
| `F8` | Recreate the sprite animation test. The stored mode index is not reset by this handler. |
| `P` | Toggle application pause (sets simulation delta to zero while paused). |
| `O` | Unpause for a single update, then return to paused state. |
| Hold `T` | Reduce simulation delta to 10% of normal speed. |
| `Esc` | Close the program when the application ImGui flag is false; close the open ImGui interface in ImGui mode. |

The pause and slow-motion controls affect delta-time-driven simulation; key-triggered operations can still run. When the developer console is fully open, the application skips the active test's update after processing global input.

### Sprite Animations

| Input | Action |
| --- | --- |
| `R` | Restart the once-only animation. |
| `A` | Select the previous animation FPS preset. |
| `D` | Select the next animation FPS preset. |

The on-screen A/D caption reverses the actual direction. Available presets are 1, 2, 5, 10, 24, 30, 60, and 120 FPS; the default is 24 FPS. The current D handler has an off-by-one wrap condition, so avoid stepping beyond the highest preset until corrected.

### Textures and Sprite Sheets

| Input | Action |
| --- | --- |
| `W` / `S` | Move selection up/down one sprite row. |
| `A` / `D` | Move selection left/right one sprite column. |

Selection remains unchanged if the requested coordinates are outside the sprite sheet.

### Text Box Simulation

| Input | Action |
| --- | --- |
| Hold `W/A/S/D` | Move the bottom-left corner up/left/down/right. |
| Hold `I/J/K/L` | Move the top-right corner up/left/down/right. |
| Hold `Left Mouse Button` | Position the bottom-left corner at the cursor, subject to minimum size. |
| Hold `Right Mouse Button` | Position the top-right corner at the cursor, subject to minimum size. |
| `Left Arrow` / `Right Arrow` | Cycle text layout modes (Shrink to Fit and Overrun). |

### Tile Heatmap

| Input | Action |
| --- | --- |
| `W/A/S/D` | Move the selected reference tile one cell up/left/down/right. |
| `F1` | Cycle goal generation: one goal, scattered goals, worm-generated goals. |
| `F2` | Cycle solid generation: none, scattered solids, worm-generated solids. |
| `F3` | Randomize/rebuild the heatmap. |
| `Up Arrow` / `Down Arrow` | Increase/decrease the displayed heat range. |
| `+` / `-` | Add/remove one solid tile and recompute the distance field. |

Keep the reference selector within the map; the movement handler does not clamp coordinates and the tile information renderer reports a fatal error for an invalid linear index.

### 2D Noise

No mode-specific interactive controls are implemented in the supplied source. Use F6/F7 to leave this scaffold.

### 3D Noise and Free-Flight Camera

| Input | Action |
| --- | --- |
| Hold `W/A/S/D` | Move forward/left/backward/right relative to camera yaw. |
| Hold `Space` | Move upward along world Z. |
| Hold `Shift` | Move downward along world Z. |
| Hold `Ctrl` | Increase movement speed by a factor of 10. |
| Mouse movement | Change camera yaw and pitch in FPS cursor mode. |
| `F1` | Toggle Debug Properties ImGui window and switch between pointer and FPS cursor modes. |
| `G` | Toggle grid visibility. |
| `N` | Toggle noise node visibility. |
| `B` | Toggle block visibility. |

### Dear ImGui Sandbox

| Input | Action |
| --- | --- |
| `F1` | Toggle the ImGui interface. |
| `Esc` | Close the interface if open. |
| Left mouse button | Interact with menu entries, buttons, and file dialogs. |

## Visual Test Modes

The factory creates these modes in enum order. F6/F7 cycles through this list.

| Mode | Class | Status |
| --- | --- | --- |
| Sprite Animations | `GameSpriteAnims` | Animation comparison implemented |
| Textures | `GameTextures` | Sprite sheet inspection implemented |
| Text Box | `GameTextBox` | Movable text bounds and layout comparison implemented |
| Heatmap | `GameHeatMap` | Distance-field visualization and map generation implemented |
| 2D Noise | `GameNoise2D` | Scaffold; graph rendering and noise computation not implemented |
| 3D Noise | `GameNoise3D` | Grid, nodes, Perlin-colored blocks, camera, and debug visibility |
| ImGui | `GameImGUI` | Interface and logging prototype; several menu actions are placeholders |

### Sprite Animation Test

Loads a 5-by-5 explosion sprite sheet and displays three playback modes side by side: Once, Loop, and Ping-Pong. All definitions use the entire sheet. The once animation has an independent elapsed timer, while looping and ping-pong animations share a timer. Changing FPS recreates the definitions and resets both timers.

### Sprite Sheet Inspector

Loads an 8-by-8 terrain sprite sheet and displays the selected sprite at a larger size alongside the reference atlas. The reference highlights the selected cell and the captions expose its zero-based coordinates, linear index, and UV bounds. This makes it possible to verify row-major indexing, texture slicing, and UV mapping.

### Bitmap Font and Text Layout

Displays the bitmap font sample text with a movable rectangular bounding box and visible corner points. Change the box using the keyboard or mouse to compare how text shrinks to fit versus overruns its bounds. The configured minimum box dimension is 50 UI units, and keyboard movement is 250 UI units per second. The sample uses a top-left alignment and 36-unit text cell height. Text entry or editing is not currently implemented.

### Tile Heatmap and Distance Field

The test allocates a 100-by-50 tile map and a separate solid map, chooses goal and obstacle coordinates, and delegates distance propagation to the engine's TileHeatMap.

- Goal strategies: single random goal, scattered goals, and random-walk (worm) generation.
- Solid strategies: no solids, scattered obstacles, and worm-generated obstacles.
- Defaults: 30 solid seeds, one goal, 100 scattered/worm goal seeds, solid worm fuel 20, goal worm fuel 70.
- Color visualization: green near goals, black at the far end of the configured range, dark gray for solid tiles.
- Reference cursor: inspect coordinates and heat values; adjust visualization range independently from the computed field.

### 2D Noise Scaffold

The class defines a graph region and editable-in-code defaults: 4 octaves, frequency 6, persistence 0.5, and lacunarity 2. The reset function restores these values. The current update, UI, and rendering methods are mostly empty; this is not a working 2D noise graph yet.

### 3D Noise Visualization

Creates a grid from approximately -50 to +50 world units, with randomly elevated nodes at integer X/Y coordinates and a 100-by-100 block-cell region. Each block column height is derived from the ceiling of the average of its four neighboring node heights, not from the Perlin value. Three octaves of deterministic 2D gradient noise determine grayscale vertex tint: base frequency 5, frequency multiplier 2, amplitude multiplier 0.5, normalized by total amplitude.

The free-flight Player camera uses a 60-degree perspective field of view, near/far planes of 0.1 and 100, and pitch clamping of ±89.9 degrees. The grid, nodes, and blocks can be viewed separately using keyboard toggles or the Debug Properties window. Despite the mode name, its noise function takes two spatial inputs and is visualized in 3D.

## Dear ImGui Interface and Tools

The ImGui mode is an editor-style UI prototype, not a complete level editor. Use F1 to show the test window, menu bar, nine-slot hotbar, and log window.

### Menu Bar

| Menu | Available entries and behavior |
| --- | --- |
| File | Import Schematic, Save Selection, Save Selection As, Save Logs, Save and Clear Logs, Clear Logs, Close GUI, Close Program |
| Edit | Undo, Redo, Copy, Paste, Rotate, Flip, Scale, Move — menu placeholders |
| Tools | Region Editor and Clipboard Viewer — placeholders |
| Window | Edit History (placeholder); Log Info toggles the log window |
| Help | About and How to Use — placeholders |

### File Dialogs

- **Import Schematic:** Opens a file browser accepting .md, .schematic, .txt, and .xml. Confirmation logs the selected path; actual importing is a TODO.
- **Save Selection:** Logs a warning that Save Selection As must be used first.
- **Save Selection As:** Opens a .schematic file dialog and logs the selected path. Actual schematic serialization is not implemented.
- Camera-space position and size are converted to ImGui viewport pixel coordinates, including inverted Y for screen positioning.

### Log Management

The log stores timestamped messages, warnings, and errors with gray, yellow, and red text respectively. File > Save Logs exports entries to `Data/Logs/YYYY-MM-DD_N.txt`, choosing the first unused numeric suffix for that date. Save and Clear Logs performs export and clears the in-memory log afterward; Clear Logs clears the current entries only. Ensure the directory exists and is writable before exporting, because the implementation does not validate the output stream.

### Hotbar Prototype

The ImGui mode draws nine numbered buttons centered at the bottom of the viewport; slot selection is a TODO. The Player separately draws eight function-key hints. HotbarSystem provides a prototype storage API, but its RemoveInfoFromSlot is unfinished, its getter's bounds check is reversed, and slot indexing/storage initialization need correction before relying on it as an inventory system.

## Functions for All Classes

This reference lists the explicitly declared member functions in all 11 game-defined classes plus the two declared constructors of the HotbarInfo struct. Public, protected, and private methods are included, as are overloads and declarations that lack definitions. Engine and third-party implementations are external to this source archive.

### App

**Files:** [`App.hpp`](Code/Game/App.hpp), [`App.cpp`](Code/Game/App.cpp)

Application lifecycle, frame timing, global input, and test-mode switching.

| Function | Description |
| --- | --- |
| `App()` | Configure the engine, create the default test mode, and call Startup. |
| `~App()` | Delete the active game and engine. |
| `void InitializeConfig()` | Empty configuration hook. |
| `void RunFrame()` | Calculate delta time, apply pause/slow-motion flags, and run engine frame phases. |
| `void Update(float deltaSeconds)` | Handle global keyboard input and update the current mode unless the console is fully open. |
| `void UpdateGamemodeFromKeyboard(float deltaSeconds)` | Cycle the mode index, shut down and delete the current instance, then recreate the selected test. |
| `void Render() const` | Clear the screen, draw the active mode, and overlay the full developer console. |
| `void SetIsQuitting()` | Set the quit flag. |
| `bool IsQuitting() const` | Return the quit flag. |
| `void UpdateInputFromKeyboard(float deltaSeconds)` | Handle timing flags, F8 reset, Esc quit, and mode navigation. |

### Game

**Files:** [`Game.hpp`](Code/Game/Game.hpp), [`Game.cpp`](Code/Game/Game.cpp)

Base class and factory for all test modes.

| Function | Description |
| --- | --- |
| `Game()` | Initialize base camera resources. |
| `~Game()` | Release base camera pointers; destructor is not virtual in the supplied header. |
| `Game* CreateNewGameOfType(GameMode type)` | Construct the requested derived GameMode; fall back to sprite animations. |
| `virtual void Update(float deltaSeconds)` | Empty virtual update hook overridden by the test modes. |
| `virtual void Render() const` | Empty virtual world-render hook. |
| `virtual void RenderUI() const` | Empty virtual UI-render hook. |
| `void Startup()` | Empty, non-virtual base startup hook. |
| `void Shutdown()` | Empty, non-virtual base shutdown hook. |
| `void InitializeCameras()` | Allocate an orthographic screen camera with 1600 by 800 UI coordinates. |
| `void ShutdownCameras()` | Delete and clear screen and player camera pointers. |

### GameSpriteAnims

**Files:** [`GameSpriteAnims.hpp`](Code/Game/GameSpriteAnims.hpp), [`GameSpriteAnims.cpp`](Code/Game/GameSpriteAnims.cpp)

Compare three animation playback behaviors.

| Function | Description |
| --- | --- |
| `GameSpriteAnims()` | Initialize cameras and texture, create definitions at default FPS, select pointer cursor. |
| `~GameSpriteAnims()` | Attempts to release texture and sprite sheet; texture deletion uses the address of the pointer and needs correction. |
| `void InitializeAnimationDefinitions(float fps)` | Replace existing definitions for Once, Loop, and Ping-Pong across the full sheet. |
| `void InitializeTextures()` | Load explosion texture and build its 5-by-5 sprite sheet. |
| `void Update(float deltaSeconds) override` | Read input and advance both animation timers. |
| `void UpdateFromInput(float deltaSeconds)` | Reset once animation with R and change FPS presets with A/D. |
| `void Render() const override` | Begin screen camera, render animations and UI, end camera. |
| `void RenderAnimations() const` | Sample frames by elapsed time, draw quads, borders and playback captions. |
| `void RenderUI() const override` | Draw mode and control explanations. |
| `void ResetFrameCounter()` | Reset both elapsed animation timers to zero. |
| `AABB2 GetAdjustedFrameBox(AABB2 const& box, Vec2 const& offset) const` | Expand an AABB by the supplied offset on each side. |

### GameTextures

**Files:** [`GameTextures.hpp`](Code/Game/GameTextures.hpp), [`GameTextures.cpp`](Code/Game/GameTextures.cpp)

Sprite atlas inspection and coordinate/index conversion.

| Function | Description |
| --- | --- |
| `GameTextures()` | Initialize cameras, texture atlas, and pointer cursor. |
| `~GameTextures()` | Attempts to release texture and sheet; texture deletion uses the address of the pointer and needs correction. |
| `void InitializeTextures()` | Load the 8-by-8 terrain atlas and set selected sprite index to zero. |
| `void Update(float deltaSeconds) override` | Delegate update to sprite selection input. |
| `void UpdateTexture(float deltaSeconds)` | Handle W/A/S/D, validate proposed coordinates, and update index. |
| `void Render() const override` | Draw the texture inspector and UI using the screen camera. |
| `void RenderTextures() const` | Draw selected sprite, full atlas, selected cell overlay, and index/coordinate/UV captions. |
| `void RenderUI() const override` | Draw mode and navigation instructions. |
| `IntVec2 GetCoordsFromIndex(int index) const` | Convert row-major sprite index to integer column and row. |
| `int GetIndexFromCoords(IntVec2 coords) const` | Convert integer column and row to row-major index. |
| `bool IsCoordsInBounds(IntVec2 coords)` | Test coordinates against sprite sheet rows and columns. |

### GameTextBox

**Files:** [`GameTextBox.hpp`](Code/Game/GameTextBox.hpp), [`GameTextBox.cpp`](Code/Game/GameTextBox.cpp)

Interactive bitmap font text layout testing.

| Function | Description |
| --- | --- |
| `GameTextBox()` | Initialize cameras, font, text box, and pointer cursor. |
| `~GameTextBox()` | Delete and clear the stored font pointer. |
| `void InitializeTextures()` | Request SquirrelFixedFont from the renderer. |
| `void InitializeTextBox()` | Set initial corners, text sample, top-left alignment and shrink-to-fit mode. |
| `void Startup()` | Declared but no definition found in supplied source. |
| `void Shutdown()` | Declared but no definition found in supplied source. |
| `void Update(float deltaSeconds) override` | Update box movement and layout mode. |
| `void UpdateTextBoxPositionFromInput(float deltaSeconds)` | Move corners via WASD/IJKL or mouse and enforce minimum-size checks. |
| `void UpdateGameMode()` | Cycle TextBoxMode using left/right arrows. |
| `void Render() const override` | Render movable box, corner markers, debug mode label, and UI. |
| `void RenderUI() const override` | Draw mode and control explanations. |
| `void RenderMovableTextBox() const` | Draw box border/background and generate bitmap font text vertices using selected mode. |
| `void RenderMovablePoints() const` | Draw discs at both corner control points. |
| `void RenderTextBoxDebug() const` | Display active text layout mode. |
| `bool IsTextBoxTooSmall(float bottomLeftSideAxis, float topRightSideAxis)` | Test if the distance between two axis coordinates is at most MIN_TEXTBOX_SIZE. |

### GameHeatMap

**Files:** [`GameHeatMap.hpp`](Code/Game/GameHeatMap.hpp), [`GameHeatMap.cpp`](Code/Game/GameHeatMap.cpp)

Tile heatmap generation, distance-field calculation, inspection and debug rendering.

| Function | Description |
| --- | --- |
| `GameHeatMap()` | Initialize cursor, generation settings, maps, reference selection and cameras. |
| `~GameHeatMap()` | Clear selected tile lists and delete map and mode-camera pointers. |
| `void InitializeHeatMaps()` | Allocate tile maps, generate solids/goals, populate distance field and record max heat. |
| `void InitializeHeatmapCamera()` | Create orthographic camera covering the tile dimensions. |
| `void SetTileSelector()` | Set reference tile to the map center. |
| `std::vector<IntVec2> GenerateSplatteredGoalTileIndex(TileHeatMap* m_heatMap, std::vector<int> tileIndexes)` | Choose random entries from the candidate index list and convert them to goal coordinates. |
| `void Update(float deltaSeconds) override` | Process heat range, reference movement, generation switches, solid modifications and reload. |
| `void UpdateHeatMapRange(float deltaSeconds)` | Adjust displayed heat range using arrows. |
| `void ToggleSolidGenerationType(float deltaSeconds)` | Cycle solid generation on F2 and request map reload. |
| `void ToggleGoalGenerationType(float deltaSeconds)` | Cycle goal generation on F1 and request map reload. |
| `void ModifyHeatMapSolidTileCount(int amount)` | Add random available solids or remove existing solids and recalculate. |
| `void ModifyHeatMapGoalTileCount(int amount)` | Remove goal entries for supported positive amounts while retaining at least one, then regenerate. |
| `void RegenerateHeatMapFromTiles()` | Reset maps, reapply solids, populate the distance field, and update max heat. |
| `void RefreshHeatMapFromKeyboard(float deltaSeconds)` | Request map rebuild when F3 is pressed. |
| `void ModifyHeatMapFromInput(float deltaSeconds)` | Handle plus/minus input to change solid tile count. |
| `void ReloadHeatMapCheck()` | Recreate the heatmap when flagged and clear the reload flag. |
| `void MoveReferenceTile(float deltaSeconds)` | Move selected coordinate by one cell using W/A/S/D. |
| `std::vector<IntVec2> GetDefaultTiles() const` | Return coordinates not found in the solid or goal lists. |
| `void Render() const override` | Render the heatmap/reference marker in world camera and labels in screen camera. |
| `void RenderHeatMap() const` | Generate colored debug-draw vertices from heat values and render them. |
| `void RenderUI() const override` | Draw mode controls and heatmap navigation hints. |
| `void RenderInfo() const` | Display current range and solid/goal generation strategy. |
| `void RenderTileSelection() const` | Render a highlighted tile at the reference coordinate. |
| `void RenderTileInfoUI() const` | Display selected tile coordinates and heat value; reject invalid linear indices. |
| `void SetNumGoalTiles(GoalTilesType numStartTiles)` | Assign the goal generation enum, rather than a literal tile count. |
| `void SetSolidGenerationType(SolidGenerationType solidGenerationType)` | Store the solid generation enum. |
| `GoalTilesType GetNumGoalTiles() const` | Return the active goal generation enum. |
| `SolidGenerationType GetSolidGenerationType() const` | Return the active solid generation enum. |
| `std::vector<IntVec2> GenerateWorms(std::vector<IntVec2> startTileIndex, int maxWormFuel, WormType wormType)` | Walk through random cardinal neighbors subject to bounds/fuel and goal obstacle checks. |
| `std::vector<IntVec2> GenerateScatteredSolids(std::vector<int>& tileIndexes, int numSolids)` | Choose random solid coordinates, mark solid-map cells and remove candidate indices. |
| `void InitializeHeatMapMode()` | Set default one-goal/scattered-solid modes and generation parameters. |

### GameNoise2D

**Files:** [`GameNoise2D.hpp`](Code/Game/GameNoise2D.hpp), [`GameNoise2D.cpp`](Code/Game/GameNoise2D.cpp)

Incomplete 2D noise graph scaffold.

| Function | Description |
| --- | --- |
| `GameNoise2D()` | Initialize the screen camera. |
| `~GameNoise2D()` | Empty destructor body. |
| `void InitializeNoiseGraph()` | Set graph AABB between 25% and 75% of screen dimensions. |
| `void Update(float deltaSeconds) override` | Placeholder; currently only marks deltaSeconds unused. |
| `void Update_ImGUI()` | Empty UI update hook. |
| `void Render() const override` | Begin and end screen camera without drawing graph geometry. |
| `void RenderUI() const override` | Empty UI render hook. |
| `void Render_ImGUI() const` | Empty ImGui render hook. |
| `void ResetDefaultValues()` | Restore octave count 4, frequency 6, persistence 0.5, lacunarity 2. |

### GameNoise3D

**Files:** [`GameNoise3D.hpp`](Code/Game/GameNoise3D.hpp), [`GameNoise3D.cpp`](Code/Game/GameNoise3D.cpp)

3D visualization of random node heights and 2D gradient noise tint.

| Function | Description |
| --- | --- |
| `GameNoise3D()` | Create Player, set FPS cursor mode, load texture atlas and initialize geometry. |
| `~GameNoise3D()` | Delete the Player pointer. |
| `void Startup()` | Initialize grid, noise nodes and blocks. |
| `void Shutdown()` | Empty shutdown hook. |
| `void CreateVisualNoiseNodes()` | Generate small AABB3 markers at integer X/Y positions with random elevations and store centers. |
| `void InitializeGrid()` | Build minor grid and colored axis/major-line geometry. |
| `void CreatePerlinNoiseBlocks()` | Sample three noise octaves for grayscale tint and generate columns from averaged node heights. |
| `float GenerateNoise_Perlin(float x, float y)` | Sample corner gradient dot products, smooth with quintic fade and bilinearly interpolate. |
| `float GetDotProductGridGradient(int ix, int iy, float fx, float fy)` | Dot the hashed lattice gradient against the displacement vector. |
| `Vec2 GetRandomGradientVector(int ix, int iy)` | Hash integer lattice coordinates into a deterministic angle and return a 2D unit vector. |
| `void Update(float deltaSeconds) override` | Update Player, optionally draw debug GUI, switch cursor mode with F1 and process debug keys. |
| `void Update_DebugKeyboard()` | Toggle grid, blocks and nodes with G/B/N. |
| `void Update_ImGUI()` | Draw Debug Properties checkboxes. |
| `void Render() const override` | Draw enabled geometry from the perspective camera, then draw screen-space UI. |
| `void RenderUI() const override` | Draw mode and navigation captions. |
| `void RenderNodes() const` | Draw cached node geometry without texture. |
| `void RenderGrid() const` | Draw cached untextured grid geometry. |
| `void RenderBlocks() const` | Bind the sprite sheet and draw cached block geometry. |
| `float GetZValueForNode(Vec2 const& value) const` | Find node center with matching X/Y within epsilon and return its Z; return FLT_MIN if absent. |

### GameImGUI

**Files:** [`GameImGUI.hpp`](Code/Game/GameImGUI.hpp), [`GameImGUI.cpp`](Code/Game/GameImGUI.cpp)

Dear ImGui interface, viewport layout, dialogs and log management.

| Function | Description |
| --- | --- |
| `GameImGUI()` | Enable pointer cursor, load fonts and add initial log message. |
| `~GameImGUI()` | Empty destructor body. |
| `void StartupFonts()` | Load Roboto regular and bold fonts and set default font when available. |
| `void Update(float deltaSeconds) override` | Update visible GUI, synchronize application flag and handle visibility toggles. |
| `void Render() const override` | Begin screen camera and render mode captions. |
| `void ToggleImGUI()` | Toggle GUI with F1 and close active GUI with Esc. |
| `void Update_ImGUI(float deltaSeconds)` | Apply theme colors, build windows and menu bar, and process file dialogs. |
| `void Update_ImGUI_LocationTest(float deltaSeconds)` | Draw the test window at a calculated screen-space position. |
| `void Update_ImGUI_MainMenuBar()` | Create menu bar and delegate to File/Edit/Tools/Window/Help builders. |
| `void Update_ImGUI_File()` | Handle dialog launches, log operations, close GUI and quit commands. |
| `void Update_ImGUI_Edit()` | Build placeholder undo/redo, clipboard and transform entries. |
| `void Update_ImGUI_Tools()` | Build placeholder Region Editor and Clipboard Viewer entries. |
| `void Update_ImGUI_Window()` | Build Edit History placeholder and toggle the log window. |
| `void Update_ImGUI_Help()` | Build placeholder About and How to Use entries. |
| `void Update_ImGUI_Hotbar()` | Center a nine-slot numbered ImGui button window near the viewport bottom. |
| `void Update_ImGUI_Log()` | Draw timestamped messages using severity-dependent colors. |
| `void RenderUI() const override` | Draw mode and switch-mode captions. |
| `ImGuiLayoutContext GetImGuiLayoutContext(Camera const& screenCamera)` | Capture camera bounds and ImGui work viewport position/dimensions. |
| `ImVec2 ConvertUIPositionToImGui(Vec2 const& uiPosition, ImGuiLayoutContext const& context)` | Map camera-space position into viewport pixels with inverted Y. |
| `ImVec2 ConvertUISizeToImGui(Vec2 const& uiSize, ImGuiLayoutContext const& context)` | Scale UI dimensions proportionally to viewport dimensions. |
| `void ImGui_SetNextFileDialogBounds(Vec2 const& uiPosition, Vec2 const& uiSize)` | Set mapped dialog position and size when appearing. |
| `void ImGui_SetNextWindowBounds(Vec2 const& uiPosition, Vec2 const& uiSize, ImGuiLayoutContext const& layout)` | Set mapped window position and size each frame. |
| `void AddMessageToLog(std::string messageText)` | Append timestamped message with TEXT_MESSAGE tag. |
| `void AddWarningToLog(std::string warningText)` | Append timestamped warning with TEXT_WARNING tag. |
| `void AddErrorToLog(std::string errorText)` | Append timestamped error with TEXT_ERROR tag. |
| `std::string GetDateTimeAsString() const` | Format local system time as [ YYYY-MM-DD | HH:MM:SS ]. |
| `std::string GetDateAsString() const` | Format local date as YYYY-MM-DD. |
| `void ImGui_ImportSchematicWindow()` | Display import dialog and log confirmed path; import remains a TODO. |
| `void ImGui_SaveSchematicWindow()` | Display Save Selection As dialog and log confirmed path; saving remains a TODO. |
| `void ImGui_SaveSchematic()` | Empty schematic serialization hook. |
| `void ImGui_SaveLogs()` | Choose first unused daily numbered filename and write log entries to it. |
| `void ImGui_ClearLogs()` | Clear the in-memory log vector. |
| `ImVec4 ConvertRgba8ToVec4(Rgba8 color)` | Map each byte color channel into a normalized floating-point ImVec4. |

### Player

**Files:** [`Player.hpp`](Code/Game/Player.hpp), [`Player.cpp`](Code/Game/Player.cpp)

Free-flight movement and perspective camera.

| Function | Description |
| --- | --- |
| `Player(Game* owner)` | Store owning Game, initialize origin and orientation, and configure camera. |
| `Player() = default` | Default constructor; uses member initialization. |
| `~Player()` | Empty destructor body. |
| `void Update(float deltaSeconds)` | Update hotbar hints, movement, rotation and camera view. |
| `void Update_HotbarSystem()` | Draw an eight-slot ImGui hotbar hint strip; no selection implementation. |
| `void Update_PlayerMovement(float deltaSeconds)` | Move in yaw-relative horizontal directions and along world Z; apply Ctrl speed factor and delta. |
| `void Update_PlayerRotation(float deltaSeconds)` | Apply cursor delta to yaw/pitch, clamp pitch and wrap yaw. |
| `void SetCameraView()` | Configure perspective projection, coordinate-basis transform, position and orientation. |
| `void Render() const` | Empty player render hook. |
| `Camera const& GetCamera() const` | Return a const reference to the embedded camera. |
| `Camera& GetCamera()` | Return a mutable reference to the embedded camera. |
| `bool IsSpeedActivated() const` | Return whether Ctrl is held. |

### HotbarSystem

**Files:** [`HotbarSystem.hpp`](Code/Game/HotbarSystem.hpp), [`HotbarSystem.cpp`](Code/Game/HotbarSystem.cpp)

Prototype nine-slot storage, derived from Player.

| Function | Description |
| --- | --- |
| `HotbarSystem()` | Default constructor; does not initialize slot pointers. |
| `HotbarSystem(Player* owner)` | Store the owning Player pointer; does not initialize slot pointers. |
| `~HotbarSystem()` | Empty destructor body. |
| `void Update(float deltaSeconds)` | Placeholder; marks deltaSeconds unused. |
| `void Render() const` | Empty render hook. |
| `void AddInfoToSlot(int slotNumber, HotbarInfo* info)` | Check slot range, warn on occupied slot and otherwise assign the info pointer; indexing needs correction. |
| `void RemoveInfoFromSlot(int slotNumber)` | Range-check only; removal not implemented. |
| `HotbarInfo* GetHotbarInfoFromSlot(int slotNumber) const` | Intended lookup; current reversed range check returns nullptr for valid slots. |
| `bool IsSlotNumberInRange(int slotNumber) const` | Return true for numbers 1 through 9. |
| `bool HasInfoInSlot(int slotNumber) const` | Test the indexed pointer for non-null; assumes valid storage index. |

### HotbarInfo

**File:** [`HotbarSystem.hpp`](Code/Game/HotbarSystem.hpp)

Data record for a hotbar entry's name. Both constructors are declared but no definitions are present in the supplied source.

| Function | Description |
| --- | --- |
| `HotbarInfo()` | Declared default constructor; no supplied implementation. |
| `HotbarInfo(std::string name)` | Declared named constructor; no supplied implementation. |

### Supporting Data Types

| Type | Purpose |
| --- | --- |
| `GameMode` | Enumerates seven test modes and the count used for wrapping selection. |
| `SolidGenerationType` | No, scattered, or worm-generated solid tiles. |
| `GoalTilesType` | One, scattered, or worm-generated goal tiles. |
| `WormType` | Selects solid versus goal behavior during random walks. |
| `TextTag` | Message, warning, and error log severity. |
| `ImGuiLayoutContext` | Stores screen camera bounds and ImGui viewport origin/dimensions. |
| `LogContext` | Stores a log string and its severity tag. |

ImGuiLayoutContext and LogContext have no explicitly declared member functions.

### GameCommon - Standalone Functions

| Function | Description |
| --- | --- |
| `void DebugDrawRing(Vec2 const& center, float radius, float thickness, Rgba8 const& color)` | Construct and draw a colored ring of given thickness and radius. |
| `void DebugDrawLine(Vec2 const& start, Vec2 const& end, float thickness, Rgba8 const& color)` | Construct and draw a thick colored line segment. |

### Main_Windows - Entry Point

| Function | Description |
| --- | --- |
| `int WINAPI WinMain(HINSTANCE applicationInstanceHandle, HINSTANCE, LPSTR commandLineString, int)` | Create the App, run frames until the quit flag is set, release App, and return to Windows. |

### Configuration Headers

- `GameCommon.hpp`: Screen and world dimensions, initial text-box dimensions and movement constants, heatmap dimensions and default generation counts, and debug draw declarations.
- `EngineBuildPreferences.hpp`: Disables engine audio for this application.
- `GameNoise3D.hpp`: Defines grid half-extents of 50 and node elevation limits of 1–5.
- `Player.hpp`: Defines speed, mouse sensitivity, and pitch bounds. The movement implementation uses a normal multiplier of 1 and boosted multiplier of 10; the DEFAULT_MOVE_SPEED constant is not used in that function.

## Implementation Notes

This README describes the supplied source snapshot; it does not claim that the executable exactly matches that source or that every prototype is complete. In addition to the placeholder features and missing assets listed above, the current application calls a non-static factory through a null Game pointer and destroys derived modes through a base pointer with a non-virtual destructor. Some mode cleanup routines also contain unsafe ownership operations. These are source-level issues to address before relying on repeated mode switching. No source code has been modified, and the Windows executable was not run or rebuilt while preparing this documentation.
