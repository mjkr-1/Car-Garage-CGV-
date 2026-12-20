# NIGHTSHIFT ULTIMATE — Quick Viva Answers

**Title:** NIGHTSHIFT — Interactive 2D Midnight Car Tuning Studio with 402 m Night Drag Strip

**Purpose:** To develop an interactive 2D visualization using pure C, OpenGL primitives, GLUT input and menus, transformations, orthographic projection, display lists, basic lighting and animation.

**What is GLUT?** A toolkit used here to create the OpenGL window, receive keyboard and mouse events, show right-click menus and schedule animation callbacks.

**Why pure C?** The implementation uses a `.c` file, classic OpenGL/GLUT function calls, C structs and standard library file I/O. No C++ syntax, external assets or game engine are required.

**Primitives?** Rectangles/quad polygons form the UI and car, triangle fans create ellipse/circle outlines, and lines form the rims, grille and lights.

**Why display lists?** The garage's static walls, beams and stage are cached with `glNewList`; repeated frames reuse them with `glCallList`, avoiding reconstructing unchanged geometry.

**Where are transformations?** `glTranslatef` positions the car and wheel objects, `glScalef` controls zoom and rim dimensions, `glRotatef` spins wheel designs, while `glPushMatrix`/`glPopMatrix` isolate coordinate systems.

**What does projection do?** `gluOrtho2D(0,1200,0,720)` produces an orthographic 2D view with no perspective convergence. Resizing preserves the 1200×720 aspect ratio via a viewport.

**How is actual OpenGL lighting demonstrated?** Ambient/diffuse light is specified with `glLightfv(GL_LIGHT0,...)`. A material and surface normal are applied to the body panel using `glMaterialfv`, `glNormal3f` and `GL_LIGHTING`. Neon/glows are separate alpha-blending effects, not a physical light-transport model.

**How is the wing visible against the black wall?** The rear spoiler/GT wing has its own independent RGB colour, highlighted top edges and coloured support struts. Its default is bright alloy silver rather than dark graphite.

**What does the RGB mixer change?** Three numeric colour channels in range 0–255 (internally stored as `float` in the range 0–1). Mouse coordinates determine the value. Each target—body, wheel rims, tint, neon, wing—has its own editable RGB triplet, and rendering reads from the chosen colours.

**How do wheel size and suspension work?** The wheel geometry uses a scalable radius; the chassis and wheel group is translated vertically by a controlled ride-height offset. This is a simplified visual setting, not a physics model.

**What are the camera presets?** Three pure-2D framing options—full car, wheel detail and rear wing detail—implemented by adjusting object translation and scale. They are not 3D cameras.

**How does save/load work?** `fprintf` saves a versioned text configuration containing selected styles, RGB channels and sizes; `fscanf` loads only after validating every value and range. It remains local to the current working directory.

**How are the menus handled?** GLUT `glutCreateMenu`, `glutAddSubMenu`, `glutAttachMenu` create a native right-click hierarchical menu. The drawn sidebar and chips have independent GLUT mouse hit testing.

**How is animation achieved?** A 16 ms GLUT timer updates animated neon, race distance, speed and wheel rotation and asks GLUT to redraw the scene. A toggle can pause updates.

**Limitations:** Stylized 2D only, basic material light instead of global illumination, simple drag-race acceleration, and manually drawn car geometry. Optional 3D mode is not yet included, because the rubric explicitly asks for an interactive 2D application.
