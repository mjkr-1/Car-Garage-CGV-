# NIGHTSHIFT ULTIMATE — Pure-C 2D Midnight Tuning Garage

**Course:** Computer Graphics and Visualization (24CS504) — Activity-Based Learning  
**Language/graphics:** C11 + classic OpenGL + GLUT. No C++, JavaScript, game engine, external images, or GUI toolkit.  
**Target machine:** 2017 Intel MacBook Pro running macOS Ventura, Apple Clang 14.

## Run on your Mac using Cursor

1. Extract this ZIP, open the `NIGHTSHIFT_2D_Ultimate` folder in **Cursor** via **File → Open Folder**.
2. In Cursor, select **Terminal → New Terminal**.
3. Run these **exact** commands:

```sh
clang -std=c11 -Wall -Wextra -DGL_SILENCE_DEPRECATION nightshift_ultimate.c -o nightshift_ultimate -framework OpenGL -framework GLUT -lm
./nightshift_ultimate
```

**Alternative:** From a terminal in this folder run `zsh run_mac.command`.

This builds `nightshift_ultimate`, keeping the original `nightshift.c` and any earlier `nightshift_pro.c` untouched. **Do not compile `cgv1.c`**; that's a different filename from an earlier repository. macOS's legacy OpenGL/GLUT frameworks are deprecated but are appropriate for this assignment. `-DGL_SILENCE_DEPRECATION` suppresses warnings; it does not change graphics behavior.

## Try this five-minute demonstration

1. In the **GARAGE**, click **WING & AERO** (left). Select **GT WING** and a bright wing colour. The wing is now independently painted and rim-lit, so it remains visible against the black wall.
2. Click **CUSTOM RGB** in the lower-right dock; drag the RED, GREEN and BLUE sliders to choose **any wing colour**. Click **DONE**. The very same colour mixer works for body paint, rim colour, window tint and neon.
3. Go to **WHEELS & RIMS**: choose **MESH / TURBINE / 5-SPOKE / SPLIT-6 / DEEP DISH**, select a rim finish, and click +/- to adjust **wheel size** and **ride height**.
4. Use the top **CAMERA** buttons to switch **FULL**, **RIM DETAIL** and **WING DETAIL**. These are intentionally *2D framing presets*, not a 3D camera.
5. Press **S** to save the build into `nightshift_build.txt` in the current working directory. Change some parts, then press **L** to restore your saved options.
6. Press **Enter** to enter the drag strip. Press **D** or **Right Arrow** to launch, **N** for nitro, **B** to return to garage.
7. **Right-click** anywhere in the graphics window to demonstrate real nested GLUT menus. Include this in your viva.

## Garage controls

| Input | Action |
| --- | --- |
| Mouse | Select categories, paint chips, styles, buttons and camera presets |
| Mouse drag | Set a precise custom RGB value in the mixer |
| Right-click | Real hierarchical GLUT menu with all modes, including Save/Load |
| 1–7 | Paint / Wheels / Windows / Neon / Headlights / Body Kit / Wing & Aero |
| X | Show/hide the RGB editor for the current colour category |
| V | Cycle FULL → RIM DETAIL → WING DETAIL camera framing |
| S / L | Save / load the current custom build |
| 9 / 0 | Smaller / larger wheels |
| z / Shift+Z | Lower / raise suspension |
| F | Cycle coloured wings |
| O | Cycle wing shape (none/lip/GT) |
| C / M | Cycle body paint preset / finish |
| W / Y | Cycle wheel spoke design / rim finish |
| T / U | Cycle window film style / tint colour |
| [ / ] | Decrease / increase window darkness |
| G / E | Cycle neon colour / effect |
| H / I | Cycle headlight style / intensity |
| K | Cycle body kit |
| +/- | Zoom current car preview |
| Left/Right (garage) | Nudge car on platform |
| Enter | Enter/restart 402 m drag race |
| Space / Esc | Pause or resume / quit |

**Tip:** Window tint colours are most visible with **SMOKED, MIRROR or GRADIENT** selected; **CLEAR** film is intentionally almost transparent. If neon colour is **OFF**, choose a colour or open its RGB mixer to activate it. If the wing is **NONE**, choose **LIP** or **GT WING** before testing wing colours.

### Race mode

| Input | Action |
| --- | --- |
| D or Right Arrow | Launch/accelerate |
| A or Left Arrow | Reduce speed |
| N | Toggle nitro and exhaust flame |
| R or Enter | Restart race |
| B | Return to garage, retaining your build |
| Space | Pause/resume |

## Full customization

- **Body paint:** 8 preset colours + custom RGB + matte/gloss/metallic surface finish.
- **Wheels:** five genuinely distinct rendered rim patterns, five rim presets + custom RGB, adjustable wheel size and suspension height, four brake calliper colours.
- **Window tint:** four film styles, six tint presets + custom RGB, four darkness levels.
- **Neon underglow:** seven preset states including OFF + custom RGB, steady/pulse/chase animation.
- **Headlights:** four styles and three brightness settings.
- **Body:** stock, sport or widebody kit.
- **Wing:** NONE/LIP/GT; six independent wing colours + custom RGB, brighter edges and coloured support arms so the wing remains visible against the dark garage.
- **Garage cameras:** FULL VEHICLE, WHEEL DETAIL and WING DETAIL. These are 2D zoom/translation presets; no actual 3D geometry is involved.
- **Save/load:** versioned local text file `nightshift_build.txt`; input is validated before loading. The file is created only when you press **S** or choose **Save Custom Build**.

## Syllabus mapping

| Required concept | Code implementation |
| --- | --- |
| OpenGL primitives | `rect`, `poly`, `quad`, `ellipse`, `ring`, `line` |
| Mouse and keyboard input | `mouse`, `dragRGB`, `key`, `special` callbacks |
| Menus/display lists | `menus`, `glutCreateMenu`, `glutAddSubMenu`, `garageList`, `glNewList`, `glCallList` |
| Geometric transformations | `glTranslatef`, `glRotatef`, `glScalef`, `glPushMatrix`, `glPopMatrix` |
| Orthographic projection | `gluOrtho2D(0,1200,0,720)` |
| Basic OpenGL lighting | `setLight` sets ambient/diffuse light, `glMaterialfv` + surface normal illuminate the main car-body polygon |
| Animation | `glutTimerFunc` drives the 402 m drag race, rotating rims and neon effects |

**Be truthful in the viva:** This is a *stylized 2D* customizer, not a photorealistic 3D car simulator. Alpha-blended underglow/headlight effects are stylized approximations; the main body has genuine fixed-function OpenGL ambient/diffuse lighting. The 'camera' buttons change 2D scale and framing, not perspective/viewpoint depth.

## Included files

- `nightshift_ultimate.c` — complete C source
- `run_mac.command` — Mac compile and run script
- `VIVA_NOTES.md` — short viva answers
- `01_Garage.png`, `02_Wing_Tab.png`, `04_RGB_Mixer.png`, `07_Wing_Closeup.png`, `08_Wheel_Size_Suspension.png`, `10_Race.png` — real screenshots from Linux GLUT test

## Test status

Compiled **without warnings or errors** in a local Linux environment using GCC and Clang (with a test-only compatibility header pointing to real runtime GL/GLUT libraries). Rendered the application under Xvfb and exercised clickable wing colours, custom RGB mixer, wheel and suspension buttons, 2D camera presets, save/load and race mode. **This exact new build has not yet been run on your Mac**; use the Mac commands above to complete that check.
