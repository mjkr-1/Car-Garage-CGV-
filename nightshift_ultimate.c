/*
 * NIGHTSHIFT 2D ULTIMATE — Midnight Tuning Studio
 * Pure ISO C (C11) + classic OpenGL/GLUT. No C++, assets or GUI toolkit.
 * Made for a 2D computer-graphics mini-project on macOS / Linux.
 * All shapes, buttons, colour chips, gradients and animations are drawn in OpenGL.
 */
#ifdef __APPLE__
#  include <GLUT/glut.h>
#else
#  include <GL/glut.h>
#endif
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "race_physics.h"

#define WIDTH 1200
#define HEIGHT 720
#define PI 3.14159265358979323846f
#define COUNT(a) ((int)(sizeof(a)/sizeof((a)[0])))

enum { GARAGE, RACE };
enum { PAINT, WHEELS, WINDOWS, UNDERGLOW, HEADLIGHTS, BODY, WING, CATEGORY_COUNT };
enum { RGB_BODY, RGB_RIMS, RGB_TINT, RGB_NEON, RGB_WING, RGB_COUNT };
typedef struct { float r,g,b; const char *name; } Colour;

static const Colour paints[] = {
    {0.71f,0.78f,0.83f,"SILVER"}, {0.83f,0.14f,0.18f,"CRIMSON"},
    {0.07f,0.27f,0.58f,"MIDNIGHT"}, {0.08f,0.09f,0.12f,"ONYX"},
    {0.75f,0.56f,0.23f,"CHAMPAGNE"}, {0.91f,0.93f,0.93f,"PEARL"},
    {0.13f,0.50f,0.43f,"EMERALD"}, {0.49f,0.27f,0.64f,"VIOLET"}
};
static const Colour rimColours[] = {
    {0.77f,0.82f,0.88f,"SILVER"}, {0.09f,0.12f,0.17f,"SATIN BLACK"},
    {0.63f,0.37f,0.17f,"BRONZE"}, {0.95f,0.94f,0.90f,"CERAMIC"},
    {0.60f,0.77f,0.91f,"CHROME"}
};
static const Colour tintColours[] = {
    {0.09f,0.12f,0.15f,"SMOKE"}, {0.09f,0.29f,0.57f,"SAPPHIRE"},
    {0.27f,0.10f,0.48f,"VIOLET"}, {0.09f,0.42f,0.30f,"FOREST"},
    {0.52f,0.28f,0.12f,"BRONZE"}, {0.24f,0.57f,0.68f,"ICE BLUE"}
};
static const Colour neonColours[] = {
    {0.00f,0.00f,0.00f,"OFF"}, {0.03f,0.83f,1.00f,"CYAN"},
    {0.66f,0.22f,1.00f,"PURPLE"}, {1.00f,0.11f,0.25f,"RED"},
    {0.12f,1.00f,0.48f,"GREEN"}, {0.97f,0.98f,1.00f,"WHITE"},
    {1.00f,0.57f,0.08f,"AMBER"}
};
static const Colour wingColours[] = {
    {0.82f,0.87f,0.94f,"ALLOY SILVER"}, {0.17f,0.78f,0.97f,"ELECTRIC BLUE"},
    {0.93f,0.29f,0.26f,"RACE RED"}, {0.90f,0.68f,0.27f,"BRUSHED GOLD"},
    {0.95f,0.96f,0.99f,"ARCTIC WHITE"}, {0.26f,0.32f,0.42f,"GUNMETAL"}
};
static const Colour calipers[] = {
    {0.93f,0.18f,0.18f,"RED"}, {0.09f,0.68f,0.95f,"BLUE"},
    {0.90f,0.73f,0.12f,"YELLOW"}, {0.16f,0.18f,0.22f,"BLACK"}
};
static const char *categories[] = {"BODY PAINT","WHEELS & RIMS","WINDOW TINT","NEON UNDERGLOW","HEADLIGHTS","BODY KIT","WING & AERO"};
static const char *rimStyles[] = {"5-SPOKE","MESH","TURBINE","SPLIT-6","DEEP DISH"};
static const char *tintStyles[] = {"CLEAR","SMOKED","MIRROR","GRADIENT"};
static const char *paintFinishes[] = {"MATTE","GLOSS","METALLIC"};
static const char *neonEffects[] = {"STEADY","PULSE","CHASE"};
static const char *lampStyles[] = {"OFF","HALOGEN","ICE LED","BLUE XENON"};
static const char *kits[] = {"STOCK","SPORT","WIDEBODY"};
static const char *spoilers[] = {"NONE","LIP","GT WING"};
static const char *intensities[] = {"LOW","MEDIUM","HIGH"};
static const float darkness[] = {0.12f,0.30f,0.50f,0.69f};

static int currentScene = GARAGE, category = PAINT;
static int paintId=0, paintFinish=2;
static int rimStyle=0, rimColour=1;
static int tintStyle=1, tintColour=0, tintLevel=2;
static int neonColour=1, neonEffect=0;
static int lampStyle=2, lampIntensity=1;
static int kitStyle=1, spoilerStyle=2, caliperColour=0, wingColour=0;
static float wheelSize=1.0f, rideHeight=0.0f;
static int cameraView=0; /* FULL CAR / RIM CLOSE-UP / REAR WING CLOSE-UP */
static int customEnabled[RGB_COUNT]={0,0,0,0,0};
static float customColours[RGB_COUNT][3]={{0}};
static int editorOpen=0, editorTarget=RGB_BODY, editorDragging=-1;
static char statusMessage[128]="READY  /  CUSTOMIZE YOUR BUILD";
static int paused=0, raceMoving=0, raceFinished=0, nitroActive=0;
static float zoom=0.93f, carOffset=0.0f, wheelAngle=0.0f;
static float elapsed=0.0f, raceSeconds=0.0f, raceDistance=0.0f, raceSpeed=0.0f, roadOffset=0.0f;
static int winW=WIDTH,winH=HEIGHT,viewportX=0,viewportY=0,viewportW=WIDTH,viewportH=HEIGHT;
static GLuint garageList=0;

/* New in Garage Ultimate: selectable engine profiles and persistent results. */
enum { ENGINE_STREET, ENGINE_SPORT, ENGINE_TRACK, ENGINE_COUNT };
static const char *engineNames[] = {"STREET", "SPORT", "TRACK"};
static const float engineAcceleration[] = {50.0f, 66.0f, 84.0f};
static const float engineMaxSpeed[] = {190.0f, 235.0f, 265.0f};
static int engineMode = ENGINE_SPORT;
static float bestRaceSeconds = 0.0f;
static unsigned screenshotNumber = 0;
static int lastRaceLogged = 0;

static void recordRaceResult(void) {
  FILE *file = fopen("nightshift_race_history.csv", "a");
  if (file) {
    long endTime = (long)time(NULL);
    /* Identical schema for every row; first row can be detected by file length. */
    if (fseek(file, 0L, SEEK_END) == 0 && ftell(file) == 0L)
      fprintf(file, "unix_timestamp,engine_profile,nitro_at_finish,time_seconds,distance_metres\n");
    fprintf(file, "%ld,%s,%d,%.3f,402\n", endTime, engineNames[engineMode], nitroActive, raceSeconds);
    fclose(file);
  }
  if (bestRaceSeconds <= 0.0f || raceSeconds < bestRaceSeconds) {
    FILE *best;
    bestRaceSeconds = raceSeconds;
    best = fopen("nightshift_best.txt", "w");
    if (best) { fprintf(best, "%.3f\n", bestRaceSeconds); fclose(best); }
  }
  lastRaceLogged = 1;
}
static void loadPersonalBest(void) {
  FILE *file = fopen("nightshift_best.txt", "r");
  float value;
  if (file) {
    if (fscanf(file, "%f", &value) == 1 && isfinite(value) && value > 0 && value < 3600)
      bestRaceSeconds = value;
    fclose(file);
  }
}
static void applyShowroomPreset(int preset) {
  int i;
  if (preset == 0) { /* Clean street look. */
    paintId=5;paintFinish=1;rimStyle=0;rimColour=0;tintStyle=1;tintLevel=1;
    neonColour=0;spoilerStyle=0;kitStyle=0;lampStyle=2;engineMode=ENGINE_STREET;
  } else if (preset == 1) { /* Race-focused setup. */
    paintId=1;paintFinish=2;rimStyle=4;rimColour=1;tintStyle=1;tintLevel=2;
    neonColour=3;spoilerStyle=2;kitStyle=2;lampStyle=3;engineMode=ENGINE_TRACK;
  } else { /* Night show car. */
    paintId=2;paintFinish=2;rimStyle=1;rimColour=4;tintStyle=3;tintLevel=3;
    neonColour=1;neonEffect=1;spoilerStyle=2;kitStyle=1;lampStyle=3;engineMode=ENGINE_SPORT;
  }
  for(i=0;i<RGB_COUNT;i++)customEnabled[i]=0;
  snprintf(statusMessage,sizeof(statusMessage),"%s PRESET APPLIED - F1 / F2 / F3",preset==0?"STREET":preset==1?"TRACK":"SHOW");
}
/* Capture the displayed (front) buffer as a portable binary PPM image. */
static void captureScreenshot(void) {
  int w=glutGet(GLUT_WINDOW_WIDTH),h=glutGet(GLUT_WINDOW_HEIGHT);
  size_t count;
  unsigned char *pixels;
  FILE *file;
  char filename[80];
  int row;
  if(w<=0 || h<=0 || w>8192 || h>8192) return;
  count=(size_t)w*(size_t)h*3u;
  pixels=(unsigned char *)malloc(count);
  if(!pixels){snprintf(statusMessage,sizeof(statusMessage),"SCREENSHOT FAILED: MEMORY");return;}
  glPixelStorei(GL_PACK_ALIGNMENT,1);
  glReadBuffer(GL_FRONT);
  glReadPixels(0,0,w,h,GL_RGB,GL_UNSIGNED_BYTE,pixels);
  snprintf(filename,sizeof(filename),"nightshift_capture_%03u.ppm",++screenshotNumber);
  file=fopen(filename,"wb");
  if(!file){free(pixels);snprintf(statusMessage,sizeof(statusMessage),"SCREENSHOT FAILED: FOLDER ACCESS");return;}
  fprintf(file,"P6\n%d %d\n255\n",w,h);
  for(row=h-1;row>=0;row--) {
    if(fwrite(pixels+(size_t)row*(size_t)w*3u,1,(size_t)w*3u,file)!=(size_t)w*3u)break;
  }
  if(fclose(file)==0 && row<0)
    snprintf(statusMessage,sizeof(statusMessage),"SCREENSHOT SAVED: %s",filename);
  else snprintf(statusMessage,sizeof(statusMessage),"SCREENSHOT WRITE FAILED");
  free(pixels);
}

/* ── Drawing primitives ───────────────────────────────────────────────── */
static float clamp(float x,float lo,float hi){return x<lo?lo:(x>hi?hi:x);}
static Colour effectiveColour(int channel,const Colour *preset){
  Colour c=*preset;
  if(customEnabled[channel]){c.r=customColours[channel][0];c.g=customColours[channel][1];c.b=customColours[channel][2];c.name="CUSTOM RGB";}
  return c;
}
static const Colour *defaultColour(int channel){
  switch(channel){
    case RGB_BODY:return &paints[paintId];case RGB_RIMS:return &rimColours[rimColour];
    case RGB_TINT:return &tintColours[tintColour];case RGB_NEON:return &neonColours[neonColour==0?1:neonColour];
    default:return &wingColours[wingColour];
  }
}
static int slotForCategory(int cat){
  switch(cat){case PAINT:return RGB_BODY;case WHEELS:return RGB_RIMS;case WINDOWS:return RGB_TINT;
  case UNDERGLOW:return RGB_NEON;case WING:return RGB_WING;default:return -1;}
}
static void showRGBEditor(int slot){int k;Colour c;if(slot<0||slot>=RGB_COUNT)return;
  if(editorOpen&&editorTarget==slot){editorOpen=0;editorDragging=-1;return;}
  editorTarget=slot;editorOpen=1;editorDragging=-1;
  if(!customEnabled[slot]){c=*defaultColour(slot);for(k=0;k<3;k++)customColours[slot][k]=k==0?c.r:k==1?c.g:c.b;}
  if(slot==RGB_NEON&&neonColour==0)neonColour=1;
}

static void rgb(float r,float g,float b){glColor3f(r,g,b);}
static void rgba(float r,float g,float b,float a){glColor4f(r,g,b,a);}
static void rect(float x,float y,float w,float h){glBegin(GL_QUADS);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
static void poly(const float *a,int n){int i;glBegin(GL_POLYGON);for(i=0;i<n;i++)glVertex2f(a[i*2],a[i*2+1]);glEnd();}
static void quad(float x1,float y1,float x2,float y2,float x3,float y3,float x4,float y4){float p[]={x1,y1,x2,y2,x3,y3,x4,y4};poly(p,4);}
static void line(float x,float y,float a,float b,float w){glLineWidth(w);glBegin(GL_LINES);glVertex2f(x,y);glVertex2f(a,b);glEnd();}
static void ellipse(float x,float y,float rx,float ry){int i;glBegin(GL_TRIANGLE_FAN);glVertex2f(x,y);for(i=0;i<=48;i++){float a=2*PI*i/48.0f;glVertex2f(x+rx*cosf(a),y+ry*sinf(a));}glEnd();}
static void ring(float x,float y,float rx,float ry,int segments){int i;glBegin(GL_LINE_LOOP);for(i=0;i<segments;i++){float a=2*PI*i/(float)segments;glVertex2f(x+rx*cosf(a),y+ry*sinf(a));}glEnd();}
static void text(float x,float y,void *font,const char *s){glRasterPos2f(x,y);while(*s)glutBitmapCharacter(font,*s++);}
static void small(float x,float y,const char *s){text(x,y,GLUT_BITMAP_HELVETICA_12,s);}
static void title(float x,float y,const char *s){text(x,y,GLUT_BITMAP_HELVETICA_18,s);}
static void blendOn(void){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);}
static void overlay(float x,float y,float w,float h,float r,float g,float b,float a){blendOn();rgba(r,g,b,a);rect(x,y,w,h);glDisable(GL_BLEND);}
static void glow(float x,float y,float rx,float ry,float r,float g,float b,float strength){int i;blendOn();for(i=5;i>=1;i--){float q=i/5.0f;rgba(r,g,b,strength*(1-q*.78f));ellipse(x,y,rx*(.26f+.17f*i),ry*(.26f+.17f*i));}glDisable(GL_BLEND);}
static void gradient(float x,float y,float w,float h,float r1,float g1,float b1,float r2,float g2,float b2){glBegin(GL_QUADS);rgb(r1,g1,b1);glVertex2f(x,y);glVertex2f(x+w,y);rgb(r2,g2,b2);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
static void outline(float x,float y,float w,float h,float r,float g,float b){rgb(r,g,b);glLineWidth(1);glBegin(GL_LINE_LOOP);glVertex2f(x,y);glVertex2f(x+w,y);glVertex2f(x+w,y+h);glVertex2f(x,y+h);glEnd();}
static void chip(float x,float y,float w,float h,const char *s,int active){rgb(active?.105f:.055f,active?.235f:.085f,active?.31f:.13f);rect(x,y,w,h);outline(x,y,w,h,active?.1f:.15f,active?.75f:.22f,active?.95f:.29f);rgb(active?.95f:.66f,active?1.0f:.76f,active?1.0f:.86f);small(x+12,y+h/2-4,s);}
static void swatch(float x,float y,const Colour *c,int active){rgb(c->r,c->g,c->b);rect(x,y,38,25);if(c->r+c->g+c->b<.35f)outline(x,y,38,25,.25f,.35f,.45f);if(active){outline(x-3,y-3,44,31,.24f,.87f,1);rgb(.22f,.88f,1);rect(x,y-7,38,2);}}
static void counterLabel(float x,float y,const char *s){rgb(.40f,.54f,.66f);small(x,y,s);}

/* ── Scene backdrop, cached in a GLUT display list ────────────────────── */
static void staticGarage(void){int i;
  gradient(0,0,WIDTH,HEIGHT,.07f,.09f,.13f,.11f,.15f,.21f);
  rgb(.085f,.105f,.14f);quad(315,310,1200,310,1200,680,315,680);
  rgb(.15f,.18f,.24f);quad(340,350,1177,350,1076,620,440,620);
  rgb(.045f,.058f,.083f);quad(388,356,1143,356,1070,591,460,591);
  rgb(.088f,.111f,.15f);quad(428,373,1106,373,1062,571,480,571);
  rgb(.023f,.031f,.046f);rect(500,391,515,147);
  for(i=0;i<7;i++){rgb(.074f,.098f,.14f);rect(503,394+i*21,510,3);}
  /* Horizontal architecture / ceiling */
  rgb(.025f,.038f,.058f);quad(315,635,1200,635,1200,720,315,720);
  rgb(.21f,.26f,.31f);line(345,631,1170,631,3);line(425,614,1088,614,2);
  rgb(.28f,.37f,.45f);rect(470,622,145,8);rect(795,622,145,8);
  /* Structural beams and a tool cabinet */
  rgb(.065f,.085f,.115f);quad(370,344,396,344,425,608,417,608);
  rgb(.075f,.105f,.14f);quad(1150,349,1181,349,1101,608,1090,608);
  rgb(.11f,.14f,.18f);rect(1060,371,88,145);
  for(i=0;i<3;i++){rgb(.26f,.32f,.37f);rect(1070,399+i*36,68,3);}
  /* Floor with simple perspective tile lines */
  gradient(320,0,880,360,.095f,.115f,.15f,.20f,.24f,.29f);
  rgb(.065f,.08f,.11f);for(i=0;i<10;i++)line(330+i*120,0,420+i*80,355,1);
  for(i=0;i<4;i++){float y=70+i*55;rgb(.13f,.15f,.19f);line(320,y,1200,y,1);}
  /* Presentation stage */
  rgb(.035f,.054f,.078f);quad(414,251,1058,251,1114,304,474,304);
  rgb(.17f,.20f,.25f);quad(430,267,1051,267,1087,301,462,301);
  rgb(.27f,.32f,.39f);line(434,266,1054,266,3);
  rgb(.03f,.66f,.85f);line(446,265,1047,265,2);
  /* Neon wall strips */
  rgb(.04f,.55f,.72f);rect(470,552,562,2);rect(409,382,3,178);
}
static void garageLighting(void){int i;for(i=0;i<2;i++){float x=540+i*330;glow(x,629,120,25,.38f,.72f,1,.11f);rgb(.72f,.87f,1);rect(x-62,626,124,6);overlay(x-128,375,256,250,.18f,.46f,.82f,.028f);}glow(768,277,338,36,.1f,.56f,.86f,.13f);}

/* ── Wheel designs: each is visually distinct and paintable ──────────── */
static void wheel(float x,float y,float radius){int i;Colour selected=effectiveColour(RGB_RIMS,&rimColours[rimColour]);const Colour *c=&selected;float a;
  glPushMatrix();glTranslatef(x,y,0);glScalef(radius/42.0f,radius/42.0f,1);
  rgb(.015f,.018f,.025f);ellipse(0,0,43,43);
  rgb(.11f,.12f,.15f);ellipse(0,0,37,37);
  rgb(.21f,.24f,.27f);ellipse(0,0,33,33);
  /* brake rotor and selectable caliper */
  rgb(.43f,.47f,.50f);ellipse(0,0,29,29);
  rgb(calipers[caliperColour].r,calipers[caliperColour].g,calipers[caliperColour].b);quad(-29,-16,-21,-18,-17,7,-25,12);
  rgb(c->r*.60f,c->g*.60f,c->b*.60f);ellipse(0,0,26,26);
  glPushMatrix();glRotatef(wheelAngle,0,0,1);
  if(rimStyle==0){ /* five-spoke */
    for(i=0;i<5;i++){a=2*PI*i/5;rgb(c->r,c->g,c->b);glLineWidth(7);line(cosf(a)*7,sinf(a)*7,cosf(a)*26,sinf(a)*26,7);}
  }else if(rimStyle==1){ /* mesh web */
    for(i=0;i<12;i++){a=2*PI*i/12;rgb(c->r,c->g,c->b);line(cosf(a)*6,sinf(a)*6,cosf(a+.26f)*27,sinf(a+.26f)*27,2);line(cosf(a)*6,sinf(a)*6,cosf(a-.26f)*27,sinf(a-.26f)*27,2);}
    rgb(c->r*.8f,c->g*.8f,c->b*.8f);ring(0,0,21,21,32);
  }else if(rimStyle==2){ /* swept turbine blades */
    for(i=0;i<9;i++){float b=2*PI*i/9;a=b+.36f;rgb(c->r,c->g,c->b);quad(cosf(b)*8,sinf(b)*8,cosf(a)*25,sinf(a)*25,cosf(a+.18f)*28,sinf(a+.18f)*28,cosf(b+.18f)*13,sinf(b+.18f)*13);}
  }else if(rimStyle==3){ /* paired spokes */
    for(i=0;i<6;i++){float b=2*PI*i/6;a=b+.075f;rgb(c->r,c->g,c->b);line(cosf(a)*9,sinf(a)*9,cosf(a)*27,sinf(a)*27,3);a=b-.075f;line(cosf(a)*9,sinf(a)*9,cosf(a)*27,sinf(a)*27,3);}
  }else{ /* classic deep dish */
    rgb(c->r*.40f,c->g*.40f,c->b*.40f);ellipse(0,0,22,22);rgb(c->r,c->g,c->b);glLineWidth(5);ring(0,0,27,27,36);
    for(i=0;i<10;i++){a=2*PI*i/10;line(cosf(a)*9,sinf(a)*9,cosf(a)*21,sinf(a)*21,3);}
  }
  rgb(.06f,.09f,.13f);ellipse(0,0,8,8);rgb(c->r,c->g,c->b);ellipse(0,0,4,4);
  glPopMatrix();glPopMatrix();
}

/* ── Car body / glass / lights ────────────────────────────────────────── */
static void glassPanel(const float *shape,int n,float highlightX,float highlightY){Colour selected=effectiveColour(RGB_TINT,&tintColours[tintColour]);const Colour *c=&selected;float dark=(tintStyle==0? .1f : darkness[tintLevel]);
  rgb(.055f,.092f,.14f);poly(shape,n);
  if(tintStyle!=0){blendOn();rgba(c->r,c->g,c->b,clamp(.38f+dark*.65f,0,1));poly(shape,n);rgba(.01f,.018f,.032f,dark*.36f);poly(shape,n);glDisable(GL_BLEND);}
  if(tintStyle==2){ /* mirror: cool metallic shine */blendOn();rgba(.75f,.88f,.97f,.25f);line(highlightX,highlightY,highlightX+73,highlightY-13,8);glDisable(GL_BLEND);}
  if(tintStyle==3){ /* gradient: stronger tone at the top */blendOn();rgba(c->r*.5f,c->g*.5f,c->b*.5f,.56f);line(highlightX-7,highlightY+11,highlightX+77,highlightY-4,18);glDisable(GL_BLEND);}
  rgb(.32f,.46f,.56f);line(highlightX-12,highlightY+14,highlightX+40,highlightY+17,1);
}
static void drawCar(float x,float y,float scale){Colour selectedPaint=effectiveColour(RGB_BODY,&paints[paintId]);
  Colour selectedNeon=effectiveColour(RGB_NEON,&neonColours[neonColour==0?1:neonColour]);
  Colour selectedWing=effectiveColour(RGB_WING,&wingColours[wingColour]);
  const Colour *p=&selectedPaint,*n=&selectedNeon,*wc=&selectedWing;
  float t=elapsed;float flicker=neonEffect==1?(0.55f+0.45f*sinf(t*4.2f)*sinf(t*4.2f)):1.0f;
  const float silhouette[]={-273,-32,-271,9,-251,30,-193,43,-131,103,38,104,119,45,219,33,264,12,269,-17,255,-43,-270,-43};
  const float rearGlass[]={-127,45,-89,92,-7,92,-7,45};
  const float frontGlass[]={8,45,8,92,34,91,105,45};
  glPushMatrix();glTranslatef(x,y,0);glScalef(scale,scale,1);
  /* contact shadow and illumination */
  blendOn();rgba(.0f,.0f,.01f,.43f);ellipse(0,-74,292,23);glDisable(GL_BLEND);
  if(neonColour>0){float shift=neonEffect==2?(sinf(t*5.0f)*75.0f):0;glow(shift,-61,275,24,n->r,n->g,n->b,.17f*flicker);glow(-95+shift,-62,110,10,n->r,n->g,n->b,.14f*flicker);rgb(n->r*.75f,n->g*.75f,n->b*.75f);rect(-214,-55,434,3);}
  /* Lowering/raising the chassis doesn't move the floor shadow or floor neon. */
  glTranslatef(0.0f,rideHeight,0.0f);
  /* light/paint work on the main silhouette only; decorative detail is unlit */
  if(lampStyle>0){GLfloat mat[]={p->r,p->g,p->b,1};glEnable(GL_LIGHTING);glEnable(GL_LIGHT0);glEnable(GL_COLOR_MATERIAL);glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,mat);glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,paintFinish==0?6.0f:paintFinish==1?70.0f:110.0f);glNormal3f(0,0,1);rgb(p->r,p->g,p->b);poly(silhouette,12);glDisable(GL_LIGHTING);}else{rgb(p->r*.58f,p->g*.58f,p->b*.58f);poly(silhouette,12);}
  /* lower side panel shade */
  rgb(p->r*.63f,p->g*.63f,p->b*.63f);quad(-260,-7,257,-7,255,-37,-269,-37);
  rgb(p->r*.83f,p->g*.83f,p->b*.83f);quad(-241,24,-182,39,219,31,254,11);
  if(paintFinish!=0){blendOn();rgba(.93f,.97f,1,paintFinish==1?.14f:.24f);quad(-219,28,-145,47,164,37,227,27);glDisable(GL_BLEND);}
  if(paintFinish==2){rgb(.82f,.9f,.96f);line(-220,-5,224,-5,1);}
  /* glass panels and trim */
  glassPanel(rearGlass,4,-106,76);glassPanel(frontGlass,4,20,78);
  rgb(.04f,.06f,.085f);line(0,42,0,-30,2);line(6,44,6,97,2);
  rgb(.65f,.75f,.83f);rect(22,25,28,3);
  rgb(.08f,.1f,.13f);quad(36,51,52,58,68,53,57,45);
  rgb(.018f,.023f,.033f);rect(-273,-42,547,12);
  /* kit changes are visually distinct */
  if(kitStyle>=1){rgb(.027f,.034f,.05f);quad(-267,-41,273,-41,267,-53,-268,-52);rgb(.17f,.23f,.3f);line(-193,-46,184,-46,3);}
  if(kitStyle==2){rgb(p->r*.53f,p->g*.53f,p->b*.53f);ellipse(-166,-33,67,31);ellipse(174,-33,67,31);rgb(.018f,.028f,.045f);ellipse(-166,-36,52,27);ellipse(174,-36,52,27);}
  /* wheels drawn on top of wheel arches */
  wheel(-166,-39,42*wheelSize);wheel(174,-39,42*wheelSize);
  /* front splitter */
  rgb(.025f,.035f,.048f);quad(245,-39,278,-35,274,-47,243,-52);
  /* Bright, fully PAINTABLE aero wing: contrasting highlights keep it visible
     against the charcoal garage. The uprights and endplates also receive the colour. */
  if(spoilerStyle==1){
    rgb(.018f,.029f,.048f);quad(-269,24,-208,32,-205,42,-272,35);
    rgb(wc->r,wc->g,wc->b);quad(-270,32,-208,37,-205,45,-273,40);
    rgb(clamp(wc->r+.20f,0,1),clamp(wc->g+.20f,0,1),clamp(wc->b+.20f,0,1));line(-269,39,-207,44,2);
  }
  if(spoilerStyle==2){
    rgb(.025f,.038f,.06f);rect(-252,32,9,37);rect(-204,32,9,37);
    rgb(wc->r*.78f,wc->g*.78f,wc->b*.78f);rect(-250,35,5,37);rect(-202,35,5,37);
    rgb(.025f,.036f,.047f);quad(-279,62,-189,62,-181,80,-284,80);
    rgb(wc->r,wc->g,wc->b);quad(-277,65,-190,65,-184,76,-281,76);
    rgb(clamp(wc->r+.22f,0,1),clamp(wc->g+.22f,0,1),clamp(wc->b+.22f,0,1));line(-278,76,-184,76,3);
    rgb(wc->r*.73f,wc->g*.73f,wc->b*.73f);quad(-281,61,-273,61,-276,83,-286,83);
    rgb(wc->r*.73f,wc->g*.73f,wc->b*.73f);quad(-195,62,-187,62,-181,82,-192,82);
    rgb(.79f,.88f,.99f);line(-284,83,-278,84,1);
  }
  /* lights */
  rgb(.84f,.05f,.09f);quad(-265,-1,-248,0,-247,13,-265,11);
  if(lampStyle!=0){float colR=lampStyle==1?1.0f:lampStyle==2?.72f:.30f;float colG=lampStyle==1?.70f:lampStyle==2?.90f:.68f;float colB=lampStyle==1?.34f:1.0f;float strength=.09f+lampIntensity*.085f;
    glow(267,5,74+lampIntensity*18,27+lampIntensity*7,colR,colG,colB,strength);
    rgb(colR,colG,colB);quad(237,8,269,8,266,18,242,19);
    blendOn();rgba(colR,colG,colB,.05f+lampIntensity*.045f);quad(274,11,424,66,424,-62,271,-9);glDisable(GL_BLEND);
  }else{rgb(.25f,.35f,.4f);quad(237,8,269,8,266,18,242,19);}
  /* exhaust flame only during nitro in race mode */
  if(currentScene==RACE&&raceMoving&&!raceFinished&&nitroActive){
    float flame[]={-267,-26,-306,-14,-298,-29,-328,-38,-270,-36};
    glow(-290,-29,46,18,.1f,.54f,1,.12f);rgb(.13f,.73f,1);poly(flame,5);
  }
  glPopMatrix();
}

/* ── Fixed-function OpenGL directional light ────────────────────────── */
static void setLight(void){GLfloat position[]={-.24f,.62f,1.0f,0};GLfloat ambient[]={.39f,.43f,.50f,1};GLfloat diffuse[]={.80f,.86f,.93f,1};
  glLightfv(GL_LIGHT0,GL_POSITION,position);glLightfv(GL_LIGHT0,GL_AMBIENT,ambient);glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse);
}

/* ── Garage left sidebar ─────────────────────────────────────────────── */
static void sidebar(void){int i;rgb(.019f,.028f,.042f);rect(0,0,313,HEIGHT);
  rgb(.04f,.67f,.87f);rect(311,0,2,HEIGHT);
  rgb(.93f,.96f,1);title(26,675,"N I G H T S H I F T");
  rgb(.32f,.78f,.95f);small(28,652,"MIDNIGHT MOTORSPORTS / TUNING STUDIO");
  rgb(.43f,.54f,.66f);small(27,606,"CUSTOMIZATION");
  for(i=0;i<CATEGORY_COUNT;i++){float y=551-i*51;int active=category==i;
    rgb(active?.078f:.035f,active?.15f:.052f,active?.20f:.078f);rect(19,y,275,42);
    if(active){rgb(.03f,.82f,1);rect(19,y,4,42);}else{rgb(.12f,.18f,.24f);rect(19,y,275,1);}
    rgb(active?.93f:.57f,active?.97f:.68f,active?1.0f:.80f);small(37,y+15,categories[i]);
    rgb(.25f,.43f,.54f);small(272,y+15,active?">":"+");
  }
  rgb(.35f,.44f,.56f);small(27,223,"CUSTOM BUILD / NIGHT EDITION");
  rgb(.055f,.16f,.23f);rect(19,118,275,57);outline(19,118,275,57,.05f,.72f,.93f);
  rgb(.80f,.94f,1);title(47,141,"ENTER DRAG STRIP  >>");
  rgb(.38f,.52f,.65f);small(27,77,"RIGHT CLICK = ADVANCED GLUT MENU");
  small(27,53,"F1/F2/F3 = PRESETS   |   J = ENGINE");
  rgb(.25f,.37f,.48f);small(27,23,"C / C11  •  OpenGL  •  GLUT");
}
static void topbar(void){rgb(.016f,.023f,.036f);rect(314,643,886,77);rgb(.045f,.61f,.79f);rect(314,642,886,2);
  rgb(.90f,.95f,1);title(345,678,"GARAGE 01  /  CUSTOM VEHICLE");
  rgb(.37f,.54f,.65f);small(348,656,"INDUSTRIAL BAY    •    SHOWROOM PREVIEW");
  rgb(.64f,.76f,.85f);small(1048,675,"2D  /  V3.0");
  rgb(.12f,.82f,.98f);small(1010,654,"READY TO TUNE");
  rgb(.55f,.83f,.9f);small(650,655,statusMessage);
  {char label[64];snprintf(label,sizeof(label),"ENGINE: %s  [J]",engineNames[engineMode]);rgb(.39f,.83f,.95f);small(695,680,label);}
}
static void dockBase(const char *heading,const char *description){rgb(.018f,.028f,.044f);rect(327,16,861,182);outline(327,16,861,182,.13f,.26f,.36f);
  rgb(.03f,.75f,.95f);rect(327,196,861,2);rgb(.88f,.95f,1);title(350,168,heading);
  rgb(.40f,.57f,.70f);small(350,146,description);
}
static void garageDock(void){int i;char status[100];
  switch(category){
    case PAINT:
      dockBase("BODY PAINT  /  FINISH","Choose a body colour and a surface finish. The paint changes the actual lit car body.");
      for(i=0;i<COUNT(paints);i++)swatch(354+i*53,91,&paints[i],paintId==i&&!customEnabled[RGB_BODY]);
      rgb(.62f,.79f,.89f);small(352,65,paints[paintId].name);
      for(i=0;i<3;i++)chip(831+i*111,88,103,32,paintFinishes[i],paintFinish==i);
      counterLabel(828,54,"MATTE / GLOSS / METALLIC");break;
    case WHEELS:
      dockBase("WHEEL DESIGN  /  RIM FINISH","Five geometric spoke patterns, five rim colours, working rotating wheels and brake calipers.");
      for(i=0;i<COUNT(rimStyles);i++)chip(350+i*165,95,150,33,rimStyles[i],rimStyle==i);
      for(i=0;i<COUNT(rimColours);i++)swatch(356+i*55,46,&rimColours[i],rimColour==i&&!customEnabled[RGB_RIMS]);
      rgb(.60f,.79f,.89f);small(650,56,"SIZE");
      chip(693,42,28,31,"-",0);chip(766,42,28,31,"+",0);
      snprintf(status,sizeof(status),"%.0f%%",wheelSize*100);rgb(.87f,.93f,1);small(726,54,status);
      rgb(.60f,.79f,.89f);small(811,56,"RIDE");
      chip(853,42,28,31,"-",0);chip(948,42,28,31,"+",0);
      snprintf(status,sizeof(status),"%+.0f",rideHeight);rgb(.87f,.93f,1);small(888,54,status);break;
    case WINDOWS:
      dockBase("WINDOW TINT  /  FILM TYPE","Choose clear, smoked, mirror or gradient film; select colour and darkness separately.");
      for(i=0;i<COUNT(tintStyles);i++)chip(350+i*208,96,194,33,tintStyles[i],tintStyle==i);
      for(i=0;i<COUNT(tintColours);i++)swatch(354+i*57,42,&tintColours[i],tintColour==i&&!customEnabled[RGB_TINT]);
      counterLabel(710,50,"DARKNESS");
      for(i=0;i<4;i++){char n[15];snprintf(n,sizeof(n),"%d",(i+1));chip(780+i*97,40,85,30,n,tintLevel==i);}
      break;
    case UNDERGLOW:
      dockBase("UNDERGLOW  /  NEON FX","Seven lighting choices including OFF; choose static, pulsing, or travelling illumination.");
      for(i=0;i<COUNT(neonColours);i++)swatch(355+i*59,91,&neonColours[i],neonColour==i&&!customEnabled[RGB_NEON]);
      rgb(.64f,.79f,.9f);small(359,64,neonColours[neonColour].name);
      for(i=0;i<3;i++)chip(787+i*128,92,116,34,neonEffects[i],neonEffect==i);
      break;
    case HEADLIGHTS:
      dockBase("HEADLIGHTS  /  INTENSITY","Choose four distinctive headlight treatments and their beam intensity.");
      for(i=0;i<COUNT(lampStyles);i++)chip(351+i*208,96,195,33,lampStyles[i],lampStyle==i);
      for(i=0;i<3;i++)chip(352+i*170,42,153,31,intensities[i],lampIntensity==i);
      break;
    case BODY:
      dockBase("BODY KIT  /  DETAILS","Switch aerodynamic packages, spoilers and brake-caliper colours.");
      for(i=0;i<COUNT(kits);i++)chip(352+i*175,96,164,33,kits[i],kitStyle==i);
      for(i=0;i<COUNT(spoilers);i++)chip(351+i*158,40,147,33,spoilers[i],spoilerStyle==i);
      counterLabel(919,124,"CALIPERS");
      for(i=0;i<COUNT(calipers);i++)swatch(919+i*58,64,&calipers[i],caliperColour==i);
      break;
    case WING:
      dockBase("WING & AERO  /  COLOUR", "High-contrast painted wings: lip spoiler or full GT aero. Dark backgrounds won't hide them.");
      for(i=0;i<COUNT(spoilers);i++)chip(352+i*175,95,164,34,spoilers[i],spoilerStyle==i);
      rgb(.57f,.75f,.88f);small(352,56,"WING COLOUR");
      for(i=0;i<COUNT(wingColours);i++)swatch(461+i*57,42,&wingColours[i],wingColour==i&&!customEnabled[RGB_WING]);
      break;
  }
  if(slotForCategory(category)>=0)chip(1022,150,147,33,"CUSTOM RGB",editorOpen&&editorTarget==slotForCategory(category));
  rgb(.45f,.57f,.68f);small(346,2,"CUSTOM RGB: LIVE COLOUR MIXER   |   V: CAMERA   |   S: SAVE   |   L: LOAD   |   ENTER: RACE");
  snprintf(status,sizeof(status),"%s  /  %s  /  %s",paints[paintId].name,rimStyles[rimStyle],kits[kitStyle]);
  rgb(.25f,.39f,.49f);small(850,211,status);
}

/* ── Camera presets, and a clickable OpenGL RGB mixer ───────────────── */
static void cameraControls(void){const char *names[]={"FULL", "RIM DETAIL", "WING DETAIL"};int i;
  rgb(.63f,.8f,.89f);small(739,615,"CAMERA");
  for(i=0;i<3;i++)chip(800+i*125,601,116,29,names[i],cameraView==i);
}
static void garageCar(void){float x=764+carOffset,y=365,s=zoom;
  if(cameraView==1){s=1.43f*zoom/.93f;x=788-174*s;y=429+39*s;}
  if(cameraView==2){s=1.60f*zoom/.93f;x=759+232*s;y=434-76*s;}
  drawCar(x,y,s);
}
static void rgbEditor(void){const char *titles[]={"BODY PAINT", "WHEEL RIMS", "WINDOW TINT", "NEON LIGHTS", "WING COLOUR"};
  const char *names[]={"RED","GREEN","BLUE"};int i;char buf[40];Colour c=effectiveColour(editorTarget,defaultColour(editorTarget));
  overlay(803,309,377,283,.015f,.027f,.047f,.97f);outline(803,309,377,283,.13f,.65f,.88f);
  rgb(.04f,.76f,.95f);rect(803,588,377,4);rgb(.91f,.96f,1);title(825,563,"CUSTOM RGB MIXER");
  rgb(.43f,.66f,.79f);small(825,539,titles[editorTarget]);
  chip(1088,546,74,30,"DONE",0);
  for(i=0;i<3;i++){float y=480-i*55, v=customColours[editorTarget][i];
    float col[3]={c.r,c.g,c.b};float r=i==0?1.0f:col[0]*.23f,g=i==1?1.0f:col[1]*.23f,b=i==2?1.0f:col[2]*.23f;
    rgb(.75f,.85f,.94f);small(825,y+13,names[i]);
    rgb(.12f,.17f,.23f);rect(878,y,248,13);
    gradient(878,y,248*v,13,r*.31f,g*.31f,b*.31f,r,g,b);
    rgb(.94f,.98f,1);rect(875+248*v,y-4,5,21);
    snprintf(buf,sizeof(buf),"%3d",(int)roundf(v*255));rgb(.81f,.91f,1);small(1138,y+2,buf);
  }
  rgb(c.r,c.g,c.b);rect(829,340,87,28);outline(829,340,87,28,.55f,.70f,.82f);
  chip(925,336,237,34,"RESTORE PRESET",0);
  rgb(.44f,.60f,.72f);small(831,320,"DRAG SLIDERS - CHANGES APPLY INSTANTLY");
}
static void setEditorChannel(float worldX){if(editorDragging>=0&&editorDragging<3){
  customColours[editorTarget][editorDragging]=clamp((worldX-878.0f)/248.0f,0,1);
  customEnabled[editorTarget]=1;
}}

/* ── Night drag strip: settings persist from customization scene ─────── */
static void raceBackdrop(void){int i;gradient(0,0,1200,720,.012f,.02f,.042f,.035f,.06f,.11f);
  rgb(.10f,.17f,.23f);ellipse(1060,578,32,32);glow(1060,578,43,43,.38f,.70f,.98f,.06f);
  /* city in distance */
  for(i=0;i<27;i++){int h=67+(i*57)%175;float x=i*49.0f-4;rgb(.035f+(i%4)*.007f,.062f,.105f);rect(x,245,46,(float)h);
    if(i%2==0){rgb(.21f,.30f,.35f);rect(x+14,260+h-28,4,5);rect(x+30,260+h-48,4,5);}
  }
  rgb(.13f,.15f,.19f);rect(0,0,1200,252);rgb(.036f,.046f,.061f);rect(0,94,1200,151);
  rgb(.44f,.52f,.58f);rect(0,245,1200,4);rect(0,88,1200,4);
  for(i=-2;i<18;i++){float x=i*124.0f-fmodf(roadOffset,124);rgb(.78f,.79f,.74f);rect(x,169,58,5);}
  for(i=-1;i<9;i++){float x=i*188.0f+44-fmodf(roadOffset*.34f,188);rgb(.24f,.31f,.39f);rect(x,242,7,127);
    glow(x+3,369,32,14,.47f,.80f,1,.10f);rgb(.72f,.86f,1);rect(x-6,367,25,4);}
}
static void raceHud(void){char s[128];rgb(.013f,.023f,.037f);rect(0,631,1200,89);rgb(.06f,.73f,.94f);rect(0,630,1200,2);
  rgb(.92f,.97f,1);title(33,687,"N I G H T S H I F T  /  DRAG STRIP");
  rgb(.40f,.65f,.77f);small(35,659,"402 M  /  MIDNIGHT RUN  /  PURE 2D");
  snprintf(s,sizeof(s),"PROFILE: %s  |  ACCEL: %.0f  |  LIMIT: %.0f KM/H",engineNames[engineMode],engineAcceleration[engineMode],engineMaxSpeed[engineMode]);
  rgb(.35f,.84f,.95f);small(400,687,s);
  if(bestRaceSeconds>0){snprintf(s,sizeof(s),"PERSONAL BEST  %.2f s",bestRaceSeconds);rgb(.62f,.88f,.92f);small(400,659,s);}
  snprintf(s,sizeof(s),"%03.0f KM/H",raceSpeed);rgb(.88f,.96f,1);title(960,683,s);
  snprintf(s,sizeof(s),"TIME  %.1fs    DISTANCE  %.0fm / 402m",raceSeconds,raceDistance);rgb(.59f,.77f,.87f);small(857,657,s);
  rgb(.017f,.027f,.042f);rect(0,0,1200,57);rgb(.42f,.58f,.72f);small(37,27,"D = DRIVE   A = BRAKE   N = NITRO   J = ENGINE   P = SCREENSHOT   SPACE = PAUSE   B = GARAGE   R = RETRY");
  if(!raceMoving&&!raceFinished){rgb(.8f,.96f,1);title(428,528,"PRESS D OR RIGHT ARROW TO LAUNCH");}
  if(raceFinished){overlay(288,397,645,149,.01f,.026f,.045f,.94f);outline(288,397,645,149,.08f,.76f,.93f);
    rgb(.21f,.9f,1);title(515,495,"FINISH LINE!");snprintf(s,sizeof(s),"402 M COMPLETED IN %.2f SECONDS",raceSeconds);
    rgb(.89f,.96f,1);small(468,462,s);small(452,431,"PRESS R TO RACE AGAIN / B FOR GARAGE");}
  if(nitroActive){rgb(.10f,.82f,1);small(698,684,"NITRO ON");}
}

/* ── GLUT display and window scaling ────────────────────────────────── */
static void projection(void){glMatrixMode(GL_PROJECTION);glLoadIdentity();gluOrtho2D(0,WIDTH,0,HEIGHT);glMatrixMode(GL_MODELVIEW);glLoadIdentity();}
static void display(void){glClearColor(.01f,.018f,.029f,1);glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);projection();glDisable(GL_LIGHTING);
  if(currentScene==GARAGE){glCallList(garageList);garageLighting();setLight();garageCar();sidebar();topbar();garageDock();cameraControls();if(editorOpen)rgbEditor();}
  else{raceBackdrop();setLight();drawCar(343,245,.73f);raceHud();}
  glDisable(GL_LIGHTING);glutSwapBuffers();
}
static void reshape(int w,int h){float scale;if(w<=0||h<=0)return;winW=w;winH=h;scale=fminf((float)w/WIDTH,(float)h/HEIGHT);
  viewportW=(int)(WIDTH*scale);viewportH=(int)(HEIGHT*scale);viewportX=(w-viewportW)/2;viewportY=(h-viewportH)/2;
  glViewport(viewportX,viewportY,viewportW,viewportH);projection();
}
static void switchGarage(void){currentScene=GARAGE;raceMoving=0;nitroActive=0;carOffset=0;}
static void restartRace(void){currentScene=RACE;raceMoving=0;raceFinished=0;lastRaceLogged=0;raceSpeed=0;raceDistance=0;raceSeconds=0;roadOffset=0;nitroActive=0;}
static void tick(int ignored){(void)ignored;
  if(!paused){elapsed+=.016f;if(currentScene==GARAGE){wheelAngle+=.16f;}else if(raceMoving&&!raceFinished){float dt=.016f;
    raceSpeed=garage_step_speed(raceSpeed,engineAcceleration[engineMode],engineMaxSpeed[engineMode],nitroActive,dt);
    raceSeconds+=dt;raceDistance=garage_step_distance(raceDistance,raceSpeed,dt);roadOffset+=raceSpeed*dt*2.15f;wheelAngle-=raceSpeed*dt*2.45f;
    if(raceDistance>=402.0f){raceDistance=402.0f;raceFinished=1;raceMoving=0;if(!lastRaceLogged)recordRaceResult();}
  }}
  glutPostRedisplay();glutTimerFunc(16,tick,0);
}

/* ── Portable save/load: human-readable local file; no external libraries ── */
static const char *saveFile="nightshift_build.txt";
static void saveBuild(void){int i,j;int v[]={paintId,paintFinish,rimStyle,rimColour,tintStyle,tintColour,tintLevel,
  neonColour,neonEffect,lampStyle,lampIntensity,kitStyle,spoilerStyle,caliperColour,wingColour,cameraView};
  FILE *f=fopen(saveFile,"w");if(!f){snprintf(statusMessage,sizeof(statusMessage),"SAVE FAILED - CHECK FOLDER PERMISSIONS");return;}
  fprintf(f,"NIGHTSHIFT_BUILD_V2\n");
  for(i=0;i<COUNT(v);i++)fprintf(f,"%d\n",v[i]);
  for(i=0;i<RGB_COUNT;i++)fprintf(f,"%d\n",customEnabled[i]);
  fprintf(f,"%.6f\n%.6f\n%.6f\n",wheelSize,rideHeight,zoom);
  for(i=0;i<RGB_COUNT;i++)for(j=0;j<3;j++)fprintf(f,"%.6f\n",customColours[i][j]);
  if(fclose(f)==0)snprintf(statusMessage,sizeof(statusMessage),"BUILD SAVED TO nightshift_build.txt");
  else snprintf(statusMessage,sizeof(statusMessage),"SAVE FAILED - DISK ERROR");
}
static void loadBuild(void){int i,j;char magic[32];FILE *f=fopen(saveFile,"r");
  int v[16],flags[RGB_COUNT];float q[3],custom[RGB_COUNT][3];
  const int maximum[16]={7,2,4,4,3,5,3,6,2,3,2,2,2,3,5,2};
  if(!f){snprintf(statusMessage,sizeof(statusMessage),"NO SAVED BUILD IN CURRENT FOLDER");return;}
  if(fscanf(f,"%31s",magic)!=1||strcmp(magic,"NIGHTSHIFT_BUILD_V2")!=0)goto bad;
  for(i=0;i<16;i++)if(fscanf(f,"%d",&v[i])!=1||v[i]<0||v[i]>maximum[i])goto bad;
  for(i=0;i<RGB_COUNT;i++)if(fscanf(f,"%d",&flags[i])!=1||(flags[i]!=0&&flags[i]!=1))goto bad;
  for(i=0;i<3;i++)if(fscanf(f,"%f",&q[i])!=1||!isfinite(q[i]))goto bad;
  if(q[0]<.82f||q[0]>1.18f||q[1]<-14.f||q[1]>26.f||q[2]<.76f||q[2]>1.12f)goto bad;
  for(i=0;i<RGB_COUNT;i++)for(j=0;j<3;j++){
    if(fscanf(f,"%f",&custom[i][j])!=1||!isfinite(custom[i][j])||custom[i][j]<0||custom[i][j]>1)goto bad;
  }
  fclose(f);f=NULL;
  paintId=v[0];paintFinish=v[1];rimStyle=v[2];rimColour=v[3];tintStyle=v[4];tintColour=v[5];tintLevel=v[6];
  neonColour=v[7];neonEffect=v[8];lampStyle=v[9];lampIntensity=v[10];kitStyle=v[11];spoilerStyle=v[12];
  caliperColour=v[13];wingColour=v[14];cameraView=v[15];wheelSize=q[0];rideHeight=q[1];zoom=q[2];
  for(i=0;i<RGB_COUNT;i++){customEnabled[i]=flags[i];for(j=0;j<3;j++)customColours[i][j]=custom[i][j];}
  editorOpen=0;editorDragging=-1;
  snprintf(statusMessage,sizeof(statusMessage),"SAVED BUILD LOADED SUCCESSFULLY");return;
bad:
  if(f)fclose(f);
  snprintf(statusMessage,sizeof(statusMessage),"INVALID SAVED BUILD - NOTHING CHANGED");
}

/* ── Real hierarchical GLUT context menus ──────────────────────────── */
static void menuAction(int id){
  if(id>=10&&id<10+COUNT(paints))paintId=id-10;
  else if(id>=30&&id<30+COUNT(rimStyles))rimStyle=id-30;
  else if(id>=40&&id<40+COUNT(rimColours))rimColour=id-40;
  else if(id>=50&&id<50+COUNT(tintStyles))tintStyle=id-50;
  else if(id>=60&&id<60+COUNT(tintColours))tintColour=id-60;
  else if(id>=70&&id<74)tintLevel=id-70;
  else if(id>=80&&id<80+COUNT(neonColours))neonColour=id-80;
  else if(id>=90&&id<93)neonEffect=id-90;
  else if(id>=100&&id<104)lampStyle=id-100;
  else if(id>=110&&id<113)lampIntensity=id-110;
  else if(id>=120&&id<123)kitStyle=id-120;
  else if(id>=130&&id<133)spoilerStyle=id-130;
  else if(id>=140&&id<143)paintFinish=id-140;
  else if(id>=150&&id<154)caliperColour=id-150;
  else if(id>=160&&id<160+COUNT(wingColours)){wingColour=id-160;customEnabled[RGB_WING]=0;}
  else if(id>=180&&id<183)cameraView=id-180;
  else if(id>=240&&id<240+RGB_COUNT)showRGBEditor(id-240);
  else switch(id){
    case 200:switchGarage();break;case 201:restartRace();break;case 202:paused=!paused;break;
    case 203:zoom=.93f;break;case 204:exit(0);break;
    case 205:saveBuild();break;case 206:loadBuild();break;
    case 207:wheelSize=clamp(wheelSize-.04f,.82f,1.18f);break;
    case 208:wheelSize=clamp(wheelSize+.04f,.82f,1.18f);break;
    case 209:rideHeight=clamp(rideHeight-4.f,-14.f,26.f);break;
    case 210:rideHeight=clamp(rideHeight+4.f,-14.f,26.f);break;
    case 211:engineMode=(engineMode+1)%ENGINE_COUNT;break;
    case 212:applyShowroomPreset(0);break;
    case 213:applyShowroomPreset(1);break;
    case 214:applyShowroomPreset(2);break;
    case 215:captureScreenshot();break;
  }
  if(id>=10&&id<10+COUNT(paints))customEnabled[RGB_BODY]=0;
  if(id>=40&&id<40+COUNT(rimColours))customEnabled[RGB_RIMS]=0;
  if(id>=60&&id<60+COUNT(tintColours))customEnabled[RGB_TINT]=0;
  if(id>=80&&id<80+COUNT(neonColours))customEnabled[RGB_NEON]=0;
  glutPostRedisplay();
}
static int menuItems(const char *const *names,int n,int base){int i,m=glutCreateMenu(menuAction);for(i=0;i<n;i++)glutAddMenuEntry(names[i],base+i);return m;}
static int menuColourItems(const Colour *cols,int n,int base){int i,m=glutCreateMenu(menuAction);for(i=0;i<n;i++)glutAddMenuEntry(cols[i].name,base+i);return m;}
static void menus(void){int paintMenu=menuColourItems(paints,COUNT(paints),10);
  int paintFinishMenu=menuItems(paintFinishes,COUNT(paintFinishes),140);
  int rimStyleMenu=menuItems(rimStyles,COUNT(rimStyles),30);
  int rimColourMenu=menuColourItems(rimColours,COUNT(rimColours),40);
  int tintStyleMenu=menuItems(tintStyles,COUNT(tintStyles),50);
  int tintColourMenu=menuColourItems(tintColours,COUNT(tintColours),60);
  const char *levels[]={"LIGHT (1)","MEDIUM (2)","DARK (3)","LIMO (4)"};
  int tintLevelMenu=menuItems(levels,4,70);
  int neonColourMenu=menuColourItems(neonColours,COUNT(neonColours),80);
  int neonFXMenu=menuItems(neonEffects,COUNT(neonEffects),90);
  int lampMenu=menuItems(lampStyles,COUNT(lampStyles),100);
  int brightnessMenu=menuItems(intensities,COUNT(intensities),110);
  int bodyMenu=menuItems(kits,COUNT(kits),120);
  int spoilerMenu=menuItems(spoilers,COUNT(spoilers),130);
  int caliperMenu=menuColourItems(calipers,COUNT(calipers),150);
  int wingColourMenu=menuColourItems(wingColours,COUNT(wingColours),160);
  const char *cameras[]={"Full Vehicle", "Wheel Detail", "Rear Wing Detail"};
  int cameraMenu=menuItems(cameras,3,180);
  const char *customNames[]={"Mix Body Paint RGB", "Mix Wheel Rim RGB", "Mix Window Tint RGB", "Mix Neon RGB", "Mix Wing RGB"};
  int rgbMenu=menuItems(customNames,RGB_COUNT,240);
  int root=glutCreateMenu(menuAction);
  glutAddSubMenu("Paint Colour",paintMenu);glutAddSubMenu("Paint Finish",paintFinishMenu);
  glutAddSubMenu("Wheel Styles",rimStyleMenu);glutAddSubMenu("Rim Finishes",rimColourMenu);
  glutAddSubMenu("Window Film",tintStyleMenu);glutAddSubMenu("Tint Colours",tintColourMenu);glutAddSubMenu("Tint Darkness",tintLevelMenu);
  glutAddSubMenu("Underglow Colours",neonColourMenu);glutAddSubMenu("Underglow Animation",neonFXMenu);
  glutAddSubMenu("Headlight Style",lampMenu);glutAddSubMenu("Headlight Intensity",brightnessMenu);
  glutAddSubMenu("Body Kit",bodyMenu);glutAddSubMenu("Wing Shape",spoilerMenu);
  glutAddSubMenu("Wing Colour",wingColourMenu);glutAddSubMenu("Brake Calipers",caliperMenu);
  glutAddSubMenu("CUSTOM RGB MIXER",rgbMenu);glutAddSubMenu("Camera Presets",cameraMenu);
  glutAddMenuEntry("Increase Wheel Size",208);glutAddMenuEntry("Decrease Wheel Size",207);
  glutAddMenuEntry("Raise Suspension",210);glutAddMenuEntry("Lower Suspension",209);
  glutAddMenuEntry("Engine Profile: Next [J]",211);
  glutAddMenuEntry("Preset: Street [F1]",212);
  glutAddMenuEntry("Preset: Track [F2]",213);
  glutAddMenuEntry("Preset: Show [F3]",214);
  glutAddMenuEntry("Screenshot PPM [P]",215);
  glutAddMenuEntry("Save Custom Build",205);glutAddMenuEntry("Load Custom Build",206);
  glutAddMenuEntry("Enter / Restart Race",201);glutAddMenuEntry("Return to Garage",200);
  glutAddMenuEntry("Pause / Resume",202);glutAddMenuEntry("Reset Zoom",203);glutAddMenuEntry("Quit",204);
  glutSetMenu(root);glutAttachMenu(GLUT_RIGHT_BUTTON);
}

/* ── Mouse hit testing and keyboards ────────────────────────────────── */
static int in(float x,float y,float bx,float by,float bw,float bh){return x>=bx&&x<bx+bw&&y>=by&&y<by+bh;}
static void mouse(int button,int state,int x,int y){float px,py;int i;
  if(button!=GLUT_LEFT_BUTTON)return;
  if(state==GLUT_UP){editorDragging=-1;return;}
  if(state!=GLUT_DOWN||viewportW==0||viewportH==0)return;
  px=(x-viewportX)*(float)WIDTH/viewportW;
  py=((winH-y)-viewportY)*(float)HEIGHT/viewportH;
  if(px<0||px>WIDTH||py<0||py>HEIGHT)return;
  if(currentScene!=GARAGE){if(in(px,py,0,635,240,85))switchGarage();glutPostRedisplay();return;}
  if(editorOpen){
    if(in(px,py,1088,546,74,30)){editorOpen=0;glutPostRedisplay();return;}
    if(in(px,py,925,336,237,34)){customEnabled[editorTarget]=0;
      {Colour c=*defaultColour(editorTarget);customColours[editorTarget][0]=c.r;
       customColours[editorTarget][1]=c.g;customColours[editorTarget][2]=c.b;}
      glutPostRedisplay();return;
    }
    for(i=0;i<3;i++){float sy=480-i*55;if(in(px,py,862,sy-9,273,34)){editorDragging=i;setEditorChannel(px);glutPostRedisplay();return;}}
    if(in(px,py,803,309,377,283))return;
    editorOpen=0;
  }
  for(i=0;i<CATEGORY_COUNT;i++){if(in(px,py,19,551-i*51,275,42)){category=i;editorOpen=0;glutPostRedisplay();return;}}
  if(in(px,py,19,118,275,57)){restartRace();glutPostRedisplay();return;}
  for(i=0;i<3;i++)if(in(px,py,800+i*125,601,116,29)){cameraView=i;glutPostRedisplay();return;}
  if(slotForCategory(category)>=0&&in(px,py,1022,150,147,33)){
    showRGBEditor(slotForCategory(category));glutPostRedisplay();return;
  }
  switch(category){
    case PAINT:
      for(i=0;i<COUNT(paints);i++)if(in(px,py,354+i*53,91,38,25)){paintId=i;customEnabled[RGB_BODY]=0;}
      for(i=0;i<3;i++)if(in(px,py,831+i*111,88,103,32))paintFinish=i;
      break;
    case WHEELS:
      for(i=0;i<COUNT(rimStyles);i++)if(in(px,py,350+i*165,95,150,33))rimStyle=i;
      for(i=0;i<COUNT(rimColours);i++)if(in(px,py,356+i*55,46,38,25)){rimColour=i;customEnabled[RGB_RIMS]=0;}
      if(in(px,py,693,42,28,31))wheelSize=clamp(wheelSize-.04f,.82f,1.18f);
      if(in(px,py,766,42,28,31))wheelSize=clamp(wheelSize+.04f,.82f,1.18f);
      if(in(px,py,853,42,28,31))rideHeight=clamp(rideHeight-4.f,-14.f,26.f);
      if(in(px,py,948,42,28,31))rideHeight=clamp(rideHeight+4.f,-14.f,26.f);
      break;
    case WINDOWS:
      for(i=0;i<COUNT(tintStyles);i++)if(in(px,py,350+i*208,96,194,33))tintStyle=i;
      for(i=0;i<COUNT(tintColours);i++)if(in(px,py,354+i*57,42,38,25)){tintColour=i;customEnabled[RGB_TINT]=0;}
      for(i=0;i<4;i++)if(in(px,py,780+i*97,40,85,30))tintLevel=i;
      break;
    case UNDERGLOW:
      for(i=0;i<COUNT(neonColours);i++)if(in(px,py,355+i*59,91,38,25)){neonColour=i;customEnabled[RGB_NEON]=0;}
      for(i=0;i<3;i++)if(in(px,py,787+i*128,92,116,34))neonEffect=i;
      break;
    case HEADLIGHTS:
      for(i=0;i<COUNT(lampStyles);i++)if(in(px,py,351+i*208,96,195,33))lampStyle=i;
      for(i=0;i<3;i++)if(in(px,py,352+i*170,42,153,31))lampIntensity=i;
      break;
    case BODY:
      for(i=0;i<COUNT(kits);i++)if(in(px,py,352+i*175,96,164,33))kitStyle=i;
      for(i=0;i<COUNT(spoilers);i++)if(in(px,py,351+i*158,40,147,33))spoilerStyle=i;
      for(i=0;i<COUNT(calipers);i++)if(in(px,py,919+i*58,64,38,25))caliperColour=i;
      break;
    case WING:
      for(i=0;i<COUNT(spoilers);i++)if(in(px,py,352+i*175,95,164,34))spoilerStyle=i;
      for(i=0;i<COUNT(wingColours);i++)if(in(px,py,461+i*57,42,38,25)){wingColour=i;customEnabled[RGB_WING]=0;}
      break;
  }
  glutPostRedisplay();
}
static void dragRGB(int x,int y){float px;
  (void)y;
  if(!editorOpen||editorDragging<0||viewportW<=0)return;
  px=(x-viewportX)*(float)WIDTH/viewportW;
  setEditorChannel(px);glutPostRedisplay();
}
static void key(unsigned char k,int x,int y){(void)x;(void)y;
  if(k>='1'&&k<='7'){category=k-'1';editorOpen=0;if(currentScene==RACE)switchGarage();glutPostRedisplay();return;}
  switch(k){
    case 27:exit(0);break;
    case 'c':case 'C':paintId=(paintId+1)%COUNT(paints);customEnabled[RGB_BODY]=0;break;
    case 'm':case 'M':paintFinish=(paintFinish+1)%3;break;
    case 'w':case 'W':rimStyle=(rimStyle+1)%COUNT(rimStyles);break;
    case 'y':case 'Y':rimColour=(rimColour+1)%COUNT(rimColours);customEnabled[RGB_RIMS]=0;break;
    case 't':case 'T':tintStyle=(tintStyle+1)%4;break;
    case 'u':case 'U':tintColour=(tintColour+1)%COUNT(tintColours);customEnabled[RGB_TINT]=0;break;
    case '[':tintLevel=(tintLevel+3)%4;break;
    case ']':tintLevel=(tintLevel+1)%4;break;
    case 'g':case 'G':neonColour=(neonColour+1)%COUNT(neonColours);customEnabled[RGB_NEON]=0;break;
    case 'e':case 'E':neonEffect=(neonEffect+1)%3;break;
    case 'h':case 'H':lampStyle=(lampStyle+1)%4;break;
    case 'i':case 'I':lampIntensity=(lampIntensity+1)%3;break;
    case 'k':case 'K':kitStyle=(kitStyle+1)%3;break;
    case 'o':case 'O':spoilerStyle=(spoilerStyle+1)%3;break;
    case 'f':case 'F':wingColour=(wingColour+1)%COUNT(wingColours);customEnabled[RGB_WING]=0;break;
    case 'v':case 'V':cameraView=(cameraView+1)%3;break;
    case 'x':case 'X':showRGBEditor(slotForCategory(category));break;
    case 's':case 'S':saveBuild();break;
    case 'l':case 'L':loadBuild();break;
    case '9':wheelSize=clamp(wheelSize-.04f,.82f,1.18f);break;
    case '0':wheelSize=clamp(wheelSize+.04f,.82f,1.18f);break;
    case 'z':rideHeight=clamp(rideHeight-4.f,-14.f,26.f);break;
    case 'Z':rideHeight=clamp(rideHeight+4.f,-14.f,26.f);break;
    case 'n':case 'N':nitroActive=!nitroActive;break;
    case 'j':case 'J':engineMode=(engineMode+1)%ENGINE_COUNT;snprintf(statusMessage,sizeof(statusMessage),"ENGINE PROFILE: %s",engineNames[engineMode]);break;
    case 'p':case 'P':captureScreenshot();break;
    case 13:restartRace();break;
    case 'b':case 'B':switchGarage();break;
    case 'r':case 'R':restartRace();break;
    case 'd':case 'D':if(currentScene==RACE&&!raceFinished)raceMoving=1;break;
    case 'a':case 'A':if(currentScene==RACE)raceSpeed=fmaxf(0,raceSpeed-20);break;
    case '+':case '=':zoom=clamp(zoom+.04f,.76f,1.12f);break;
    case '-':case '_':zoom=clamp(zoom-.04f,.76f,1.12f);break;
    case ' ':paused=!paused;break;
  }
  glutPostRedisplay();
}
static void special(int k,int x,int y){(void)x;(void)y;
  if(k==GLUT_KEY_F1||k==GLUT_KEY_F2||k==GLUT_KEY_F3){
    applyShowroomPreset(k-GLUT_KEY_F1);switchGarage();glutPostRedisplay();return;
  }
  if(currentScene==GARAGE){if(k==GLUT_KEY_LEFT)carOffset=clamp(carOffset-10,-55,65);if(k==GLUT_KEY_RIGHT)carOffset=clamp(carOffset+10,-55,65);}
  else{if(k==GLUT_KEY_RIGHT&&!raceFinished)raceMoving=1;if(k==GLUT_KEY_LEFT)raceSpeed=fmaxf(0,raceSpeed-20);}
  glutPostRedisplay();
}
int main(int argc,char **argv){
  glutInit(&argc,argv);glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGBA|GLUT_DEPTH);glutInitWindowSize(WIDTH,HEIGHT);
  glutCreateWindow("NIGHTSHIFT ULTIMATE - Midnight Car Customizer | Pure C OpenGL GLUT");
  glDisable(GL_DEPTH_TEST);glShadeModel(GL_SMOOTH);glEnable(GL_NORMALIZE);
  garageList=glGenLists(1);glNewList(garageList,GL_COMPILE);staticGarage();glEndList();
  glutDisplayFunc(display);glutReshapeFunc(reshape);glutKeyboardFunc(key);glutSpecialFunc(special);glutMouseFunc(mouse);glutMotionFunc(dragRGB);
  loadPersonalBest();menus();glutTimerFunc(16,tick,0);glutMainLoop();return 0;
}
