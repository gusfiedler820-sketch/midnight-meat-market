#include <3ds.h>
#include <citro2d.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define SW 400.0f
#define SH 240.0f
#define WORLD_W 1600.0f
#define PLAYER_W 14.0f
#define PLAYER_H 22.0f
#define FLOOR_Y 205.0f

typedef struct { float x, y, w, h; } Rect;

static float px = 34.0f, py = FLOOR_Y - PLAYER_H;
static float vx = 0.0f, vy = 0.0f, cameraX = 0.0f;
static bool grounded = false;
static int collectibles = 0, deaths = 0;
static bool got[5] = {false,false,false,false,false};

static Rect platforms[] = {
    {0,205,240,35}, {275,185,105,18}, {420,155,115,18},
    {590,190,150,18}, {790,165,120,18}, {970,135,130,18},
    {1170,180,150,18}, {1400,155,200,18}
};
static Rect hazards[] = {
    {245,218,25,22}, {550,218,34,22}, {920,218,34,22}, {1335,218,42,22}
};
static Rect loot[] = {
    {180,178,10,10}, {340,158,10,10}, {650,163,10,10},
    {1015,108,10,10}, {1470,128,10,10}
};

static u32 col(int r,int g,int b,int a) { return C2D_Color32(r,g,b,a); }

static bool overlap(float ax,float ay,float aw,float ah, Rect b) {
    return ax < b.x+b.w && ax+aw > b.x && ay < b.y+b.h && ay+ah > b.y;
}

static void rect(float x,float y,float w,float h,u32 c) {
    C2D_DrawRectSolid(x,y,0.0f,w,h,c);
}

static void draw_world(void) {
    // Sickly midnight palette
    rect(0,0,SW,SH,col(15,8,27,255));
    // distant meat-market skyline
    for (int i=0;i<18;i++) {
        float x = (float)(i*31) - fmodf(cameraX*0.22f,31.0f);
        rect(x,75+(i%4)*9,18,130-(i%4)*9,col(35,18,42,255));
        rect(x+5,91+(i%4)*9,4,5,col(150,42,92,255));
    }
    // moon / suspicious overhead orb
    rect(320,25,28,28,col(232,105,151,255));
    rect(326,20,16,38,col(232,105,151,255));
    rect(315,31,38,16,col(232,105,151,255));

    for (unsigned i=0;i<sizeof(platforms)/sizeof(platforms[0]);i++) {
        Rect p=platforms[i];
        float x=p.x-cameraX;
        if (x+p.w<0 || x>SW) continue;
        rect(x,p.y,p.w,p.h,col(68,37,55,255));
        rect(x,p.y,p.w,4,col(202,75,111,255));
        for (float bx=x+8;bx<x+p.w-5;bx+=22) rect(bx,p.y+9,7,3,col(112,62,80,255));
    }
    for (unsigned i=0;i<sizeof(hazards)/sizeof(hazards[0]);i++) {
        Rect h=hazards[i]; float x=h.x-cameraX;
        if (x+h.w<0 || x>SW) continue;
        rect(x,h.y,h.w,h.h,col(230,35,82,255));
        rect(x+4,h.y-5,4,5,col(255,120,90,255));
        rect(x+15,h.y-5,4,5,col(255,120,90,255));
    }
    for (int i=0;i<5;i++) if (!got[i]) {
        float x=loot[i].x-cameraX;
        rect(x,loot[i].y,10,10,col(255,220,70,255));
        rect(x+3,loot[i].y-3,4,16,col(255,245,160,255));
    }

    // Barry: tiny suit, enormous head, deeply regrettable haircut.
    float bx=px-cameraX;
    rect(bx+3,py+5,9,13,col(220,174,130,255));
    rect(bx+2,py+2,11,7,col(240,194,151,255));
    rect(bx+1,py,13,4,col(35,18,35,255));
    rect(bx+5,py+5,2,2,col(15,8,15,255));
    rect(bx+10,py+5,2,2,col(15,8,15,255));
    rect(bx+4,py+13,8,7,col(90,35,80,255));
    rect(bx+3,py+20,4,3,col(20,15,25,255));
    rect(bx+10,py+20,4,3,col(20,15,25,255));

    // Gerald's floating, judgemental speech bubble.
    rect(12,12,176,28,col(45,22,48,230));
    rect(12,12,176,2,col(255,85,140,255));
}

int main(int argc, char* argv[]) {
    (void)argc; (void)argv;
    gfxInitDefault();
    consoleInit(GFX_BOTTOM, NULL);
    C3D_Init(C3D_DEFAULT_CMDBUF_SIZE);
    C2D_Init(C2D_DEFAULT_MAX_OBJECTS);
    C2D_Prepare();
    C3D_RenderTarget* top = C2D_CreateScreenTarget(GFX_TOP, GFX_LEFT);

    printf("THE MIDNIGHT MEAT MARKET\n");
    printf("-----------------------\n");
    printf("FLOOR ZERO: THE ARRIVAL\n\n");
    printf("CIRCLE PAD  : move\n");
    printf("A           : jump\n");
    printf("START       : quit\n\n");
    printf("GERALD SAYS:\n");
    printf("\"You look like a tax\n");
    printf(" write-off with legs.\"\n\n");

    while (aptMainLoop()) {
        hidScanInput();
        u32 kDown=hidKeysDown();
        u32 kHeld=hidKeysHeld();
        if (kDown & KEY_START) break;

        float axis=0;
        circlePosition cp;
        hidCircleRead(&cp);
        if (cp.dx > 30 || (kHeld & KEY_DRIGHT)) axis=1;
        if (cp.dx < -30 || (kHeld & KEY_DLEFT)) axis=-1;
        vx=axis*2.1f;
        px+=vx;
        if (px<0) px=0;
        if (px>WORLD_W-PLAYER_W) px=WORLD_W-PLAYER_W;

        if ((kDown & KEY_A) && grounded) { vy=-6.2f; grounded=false; }
        vy+=0.28f;
        if (vy>5.5f) vy=5.5f;
        py+=vy;
        grounded=false;

        // Land on platform tops.
        for (unsigned i=0;i<sizeof(platforms)/sizeof(platforms[0]);i++) {
            Rect p=platforms[i];
            if (px+PLAYER_W>p.x && px<p.x+p.w &&
                py+PLAYER_H>=p.y && py+PLAYER_H<=p.y+12 && vy>=0) {
                py=p.y-PLAYER_H; vy=0; grounded=true;
            }
        }

        // Pickups.
        for (int i=0;i<5;i++) if (!got[i] && overlap(px,py,PLAYER_W,PLAYER_H,loot[i])) {
            got[i]=true; collectibles++;
            printf("\x1b[20;0HGERALD: Nice. You found\nobject %d. Don't lick it.\n",collectibles);
        }

        bool dead = py>SH+20;
        for (unsigned i=0;i<sizeof(hazards)/sizeof(hazards[0]);i++)
            if (overlap(px,py,PLAYER_W,PLAYER_H,hazards[i])) dead=true;
        if (dead) {
            px=34; py=FLOOR_Y-PLAYER_H; vx=vy=0; deaths++;
        }

        cameraX=px-130;
        if (cameraX<0) cameraX=0;
        if (cameraX>WORLD_W-SW) cameraX=WORLD_W-SW;

        C3D_FrameBegin(C3D_FRAME_SYNCDRAW);
        C2D_TargetClear(top,col(10,5,18,255));
        C2D_SceneBegin(top);
        draw_world();
        C3D_FrameEnd(0);

        gfxFlushBuffers();
        gfxSwapBuffers();
        gspWaitForVBlank();
        (void)deaths;
    }

    C2D_Fini();
    C3D_Fini();
    gfxExit();
    return 0;
}
