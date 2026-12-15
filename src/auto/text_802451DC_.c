// Code of main that had no source file yet: decomp.wtf gave it this one.
// split_file divides it into the game's real files (file_status shows its range).

extern int setActiveWindowMenuIndex(int);
extern int releaseArtSet(int);
extern int fn_80128668(void *);
extern int hideActiveWindowGroup(int);
extern int showActiveWindowGroup(int);
extern int disableActiveWindowGroup(int);
extern void *barWidgetVTable[];
extern void *gSaveInterface;
extern int loadFontTexture(void *);
extern int gxGetImageArt(void *);
extern int releaseImageArt(void *);
extern void Abend_Log(const char *, ...);
extern int releaseFontBlock(void *);
extern int fn_802451DC(void *, int);
extern int destroySaveInterface(void *, int);
extern int requestSpeakerRefreshSkip();
extern int runDescriptorUiFlow(int *, int, int, int);
extern int strlen(const char *);
__declspec(section ".sdata") extern void *lbl_8055BE68;
__declspec(section ".sdata") extern void *lbl_8055BAC0;
extern char lbl_80343148[];
extern int lbl_802FA364[5];
extern void syncActiveWindowGroups(void);
__declspec(section ".sdata") extern void *lbl_8055BE70;
__declspec(section ".sdata") extern void *lbl_8055BE78;
extern int lbl_80498890[5];
int fn_802451DC(void *object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) fn_80128668(object);
    return (int)object;
}

/* Destructor/teardown helper for the global menu/status object: clear the global instance pointer and optionally delete the object when deleteFlag > 0. */
/* Clear the global save-interface pointer and free the object when deleteFlag > 0; return it. */ int destroySaveInterface(void *iface, int deleteFlag) {
    extern void *gSaveInterface;
    if (iface != 0) {
        gSaveInterface = 0;
        if (deleteFlag > 0) {
            fn_80128668(iface);
        }
    }
    return (int)iface;
}

extern char mcStatusDesc[];
extern float menuTextZero;

// mcStatusDesc is the static description of the "mc_status" screen: its J3D
// layout name at +0x00, the image to fetch at +0x60, the message printed when
// that image is missing at +0x78 and the gText font file to load at +0xB4.

// The drawing context initMenuTextContext builds from that block and releaseMenuTextContext
// releases; fn_80245360 draws a menu title, description and items through it.
struct MenuTextContext {
    int unused0;    /* +0x00 */
    int image;      /* +0x04 the layout's image, fetched by name */
    int image2;     /* +0x08 a second image; none while the context starts up */
    int font;       /* +0x0C gText font block, loaded from its .gtx name */
    int font2;      /* +0x10 the same font loaded again, so a second use count */
    float xOffset;  /* +0x14 added to every x the printers are given */
};

#pragma push
#pragma processor 750
#pragma scheduling invalid_target
/* Loads what the "mc_status" screen draws with into `context`: its image,
   fetched by the name in the static description block (gxGetImageArt refuses
   names over 15 characters, and the block's own message is printed when the
   image is not there), then its gText font twice; the rest is cleared. */
/* Load the mc_status screen's image and gText font (loaded twice for two use counts) into a MenuTextContext; clear the rest. */ int initMenuTextContext(struct MenuTextContext *context) {
    char *desc = mcStatusDesc; /* the "mc_status.lyt" description block */
    int result;
    float value;

    result = gxGetImageArt(desc + 0x60); /* the image's name */
    context->image = result;
    if (result == 0) {
        Abend_Log(desc + 0x78); /* printed once when the image is missing */
    }
    context->image2 = 0;
    context->font2 = loadFontTexture(desc + 0xB4); /* the font's .gtx name */
    result = loadFontTexture(desc + 0xB4);
    value = menuTextZero;
    context->font = result;
    context->xOffset = value;
}
#pragma scheduling on
#pragma pop

extern int sScreenWidth, sScreenHeight, screenWidthPx, screenHeightPx;
extern const float lbl_80563834, lbl_80563838, lbl_8056383C, lbl_80563840, lbl_80563844, lbl_80563848, lbl_8056384C, lbl_80563850, lbl_80563854, lbl_80563858, lbl_8056385C, lbl_80563860, lbl_80563864, lbl_80563868, lbl_8056386C, lbl_80563870, lbl_80563874, lbl_80563878, lbl_8056387C, lbl_80563888, lbl_8056388C, lbl_80563890;
extern const double lbl_80563880;
extern char lbl_80343080[];
extern char lbl_8055BE50, lbl_8055BE58, lbl_8055BE5C;
extern int initPadStates(void);
extern int isInputPending(void);
extern int readLatestKey(void);
extern int KERNEL_WaitMilliseconds(int);
extern int KERNEL_GetTimeMs(void);
extern double sin(double);
extern void gxDrawPictureAt(int, int, float, float, float);
extern void drawFormattedTextLine(int, int, int, void *, void *, float, float, float, float, float, ...);
extern float s_floatEpsilon[];
extern char lbl_8055BE60, lbl_8055BE64;
extern void DrawList_beginFrame(void);
extern void DrawList_setViewport(int, int, int, int);
extern void HomeMenu_applySavedFade(int);
extern void fn_80230B5C(void *);
extern void DrawList_loadMatrix(void *);
extern void setCameraProjection(float, float, float);
extern void gxDrawPicture(int, float, float, float, float, float, int);
extern void DrawList_beginOrthoDefault(void);
extern void drawSolidScreenQuad(int, int, int, int, int);
extern void DrawList_endOrtho(void);
extern void drawTextLine(char *, int, int, int, float, float, float, float, float);
extern float getTextWidth(int, char *, float);
extern void gameStrcat(char *, char *);
extern void fn_802335F0(char *, int, float, float);
extern void DrawList_drawLetterboxBars(int);
extern void DrawList_shutdown(void);
extern void endFrameFlush(void);
extern char *strcpy(char *, const char *);

struct MenuItem {
    char *name;
    int value;
};

struct Menu {
    char *title;
    char *desc;
    void *unk8;
    int (*callback)(int *);
    int selected;
    int count;
    struct MenuItem items[1];
};

/* releaseMenuTextContext: release the layout images and gText font handles held by a menu drawing context and clear their slots. */
void releaseMenuTextContext(struct MenuTextContext *context) {
    void *image;
    image = (void *)context->image;
    if (image) releaseImageArt(image);
    image = (void *)context->image2;
    context->image = 0;
    if (image) releaseImageArt(image);
    context->image2 = 0;
    releaseFontBlock((void *)context->font);
    releaseFontBlock((void *)context->font2);
    context->font = 0;
    context->font2 = 0;
}

#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma opt_unroll_loops off
extern void *memset(void *, int, unsigned int);
#pragma scheduling 603
#pragma cplusplus on
extern "C" int playUiSound(int);
extern "C" int fn_80245360(int *a, struct Menu *b)
{
  int sp8;
  char obj[0x30];
  char text[0x200];
  char *s;
  float y;
  int selected = b->selected;

  for (;;)
  {
    float w;
    float h;
    float x0;
    float x1;
    float fx;
    float fy;
    char *desc;
    DrawList_beginFrame();
    DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
    HomeMenu_applySavedFade(2);
    fn_80230B5C(obj);
    DrawList_loadMatrix(obj);
    setCameraProjection(1.0f, 1000.0f, 1.4399f);
    w = (float)(screenWidthPx + 1);
    h = (float)(screenHeightPx + 1);
    x0 = (-1.0f * (float)screenWidthPx) / 2.0f - 1.0f;
    x1 = 1.0f + (float)screenHeightPx / 2.0f;
    if (a[1] != 0)
    {
      gxDrawPicture(a[1], x0, x1, 0.0f, w, h, 0);
    }
    else
    {
      DrawList_beginOrthoDefault();
      drawSolidScreenQuad(0, 0, (int)w, (int)h, 0xFF000000);
      DrawList_endOrtho();
    }
    s = b->title;
    desc = b->desc;
    y = 145.0f;
    if (strlen(s) != 0)
    {
      drawTextLine(s, a[3], 0xFF000000, 12, 2.0f + ((float *)a)[5], y - 2.0f, 1.0f, 0.0f, 1.0f);
      drawTextLine(s, a[3], -1, 12, ((float *)a)[5], y, 1.0f, 0.0f, 1.0f);
    }
    y -= 40.0f;
    strcpy(text, desc);
    s = text;
    while (strlen(s) != 0)
    {
      char buf[0x200] = {0};
      char *last_space;
      char *p_buf;
      unsigned int j;
      char save;
      last_space = 0;
      p_buf = buf;
      j = 0;
      while ((j < strlen(s)) && (getTextWidth(a[3], buf, 1.0f) < 480.0f))
      {
        char ch = s[j];
        char *curr = &s[j];
        if (ch == ' ')
        {
          last_space = curr;
        }
        else if (ch == '^')
        {
          *curr = ' ';
        }
        j++;
        *(p_buf++) = *curr;
        *p_buf = 0;
      }

      save = 0;
      if (j != strlen(s))
      {
        if (last_space == 0)
        {
          last_space = &s[j];
          save = s[j];
        }
        *last_space = 0;
      }
      else
      {
        last_space = (&s[j]) - 1;
      }
      drawTextLine(s, a[3], 0xFF000000, 12, 2.0f + ((float *)a)[5], y - 2.0f, 0.9f, 0.0f, 1.0f);
      drawTextLine(s, a[3], -1, 12, ((float *)a)[5], y, 0.9f, 0.0f, 1.0f);
      if (save == 0)
      {
        s = last_space + 1;
      }
      else
      {
        *last_space = save;
        s = last_space;
      }
      y -= 20.0f;
    }

    y = -70.0f;
    {
      void *item_ptr = b;
      int i = 0;
      while (i < b->count)
      {
        float wave = (float)sin((3.0f * (float)KERNEL_GetTimeMs()) / 1000.0f);
        float alpha = 255.0f * (0.75f + (0.25f * wave));
        int color;
        drawTextLine(*((char **)(((char *)item_ptr) + 0x18)), a[3], 0xFF000000, 12, 2.0f + ((float *)a)[5], y - 2.0f, 1.0f, 0.0f, 1.0f);
        if (selected == i)
        {
          color = (((int)alpha) << 24) | 0x00FFD03F;
        }
        else
        {
          color = 0xC8646464;
        }
        drawTextLine(*((char **)(((char *)item_ptr) + 0x18)), a[3], color, 12, ((float *)a)[5], y, 1.0f, 0.0f, 1.0f);
        y -= 20.0f;
        item_ptr = ((char *)item_ptr) + 8;
        i++;
      }
    }
    fx = 155.0f;
    fy = -140.0f;
    if (a[2] != 0)
    {
      char *accept = &lbl_8055BE50;
      gxDrawPictureAt(a[2], 0, 4.0f + (fx + (0.5f * getTextWidth(a[4], accept, 1.0f))), 3.0f + fy, 0.0f);
      drawFormattedTextLine(a[4], -1, 9, &lbl_8055BE58, accept, fx, fy, 0.0f, 0.5f, 1.0f);
    }
    else
    {
      drawFormattedTextLine(a[4], -1, 12, lbl_80343080, &lbl_8055BE5C, fx, fy, 0.0f, 0.5f, 1.0f);
    }
    DrawList_drawLetterboxBars(1);
    DrawList_shutdown();
    endFrameFlush();
    initPadStates();
    if (isInputPending())
    {
      switch ((unsigned short)readLatestKey())
      {
        case 0x126:
          if (selected > 0)
          {
            playUiSound(0);
            selected--;
          }
          break;

        case 0x128:
          if ((selected + 1) < b->count)
          {
            playUiSound(0);
            selected++;
          }
          break;

        case 0xd:
          playUiSound(2);
          return *((int *)((((char *)b) + 0x1C) + (selected * 8)));
      }
    }
    {
      int (*callback)(int *) = b->callback;
      if (callback != 0)
      {
        sp8 = -1;
        if (callback(&sp8) == 1)
        {
          return sp8;
        }
      }
    }
    KERNEL_WaitMilliseconds(5);
  }
}
#pragma cplusplus reset
extern double fabs(double);
#pragma push
#pragma processor 750
#pragma use_lmw_stmw off
#pragma unroll off
extern double __fabs(double);
void fn_8024590C(int *a, int *b)
{
  char obj[0x30];
  char tail[0x40];
  struct 
  {
    int a;
    int b;
  } buf[64];
  char text[0x1FC];
  int i;
  int j;
  char save;
  char *s;
  char *split;
  char *p;
  char *line;
  float step;
  float shadow;
  float limit;
  float h;
  float w;
  float y;
  float f;
  float x1;
  float x0;
  DrawList_beginFrame();
  DrawList_setViewport(0, 0, sScreenWidth, sScreenHeight);
  HomeMenu_applySavedFade(2);
  fn_80230B5C(obj);
  DrawList_loadMatrix(obj);
  setCameraProjection(lbl_80563834, lbl_80563838, lbl_8056383C);
  w = (float) (screenWidthPx + 1);
  h = (float) (screenHeightPx + 1);
  x0 = lbl_80563840 * ((float) screenWidthPx);
  x0 = (x0 * lbl_80563844) - lbl_80563834;
  x1 = lbl_80563834 + (((float) screenHeightPx) * lbl_80563844);
  if (a[1] != 0)
  {
    gxDrawPicture(a[1], x0, x1, menuTextZero, w, h, 0);
  }
  else
  {
    DrawList_beginOrthoDefault();
    drawSolidScreenQuad(0, 0, (int) w, (int) h, 0xFF000000);
    DrawList_endOrtho();
  }
  s = (char *) b[0];
  split = (char *) b[1];
  y = lbl_80563848;
  if (strlen(s) != 0)
  {
    drawTextLine(s, a[3], 0xFF000000, 12, lbl_8056384C + ((float *) a)[5], y - lbl_8056384C, lbl_80563834, menuTextZero, lbl_80563834);
    drawTextLine(s, a[3], -1, 12, ((float *) a)[5], y, lbl_80563834, menuTextZero, lbl_80563834);
  }
  y -= lbl_80563850;
  strcpy(text, split);
  limit = lbl_80563854;
  shadow = lbl_8056384C;
  step = lbl_8056385C;
  line = text;
  while (strlen(line) != 0)
  {
    {
      volatile int *vp = (volatile int *) buf;
      for (i = 0; (i + 1) <= 0x80; i++)
      {
        vp[i] = 0;
      }

    }
    j = 0;
    split = 0;
    do
    {
      p = line + j;
      if ((*p) == 32)
      {
        split = p;
      }
      else
        if (((*p) & 0xFFFF) == 94)
      {
        if (1)
        {
          *p = 32;
        }
      }
      ((char *) buf)[j] = *p;
      j++;
      ((char *) buf)[j] = 0;
    }
    while ((((unsigned) j) < strlen(line)) && (getTextWidth(a[3], (char *) buf, lbl_80563834) < limit));
    save = 0;
    if (((unsigned) j) != strlen(line))
    {
      if (split == 0)
      {
        split = line + j;
        save = *split;
      }
      *split = 0;
    }
    else
    {
      split = (line + j) - 1;
    }
    drawTextLine(line, a[3], 0xFF000000, 12, shadow + ((float *) a)[5], y - shadow, lbl_80563858, menuTextZero, lbl_80563834);
    drawTextLine(line, a[3], -1, 12, ((float *) a)[5], y, lbl_80563858, menuTextZero, lbl_80563834);
    if (save == 0)
    {
      line = split + 1;
    }
    else
    {
      *split = save; line = split;
    }
    y -= step;
  }

  f = ((float *) b)[2];
  if (!(((float) __fabs(f)) <= s_floatEpsilon[0]))
  {
    strcpy(tail, &lbl_8055BE60);
    for (i = 0; i < ((int) (lbl_80563888 * f)); i++)
    {
      gameStrcat(tail, &lbl_8055BE64);
    }

    fn_802335F0(tail, a[4], lbl_8056388C, lbl_80563890);
  }
  DrawList_drawLetterboxBars(1);
  DrawList_shutdown();
  endFrameFlush();
}
#pragma pop

extern int fn_8012C33C(void *, void *);
extern int playUiSound(int);
extern char lbl_8034308C[];
#pragma cplusplus on
/* Mark the dialog object active (0x1C), record whether the mc_dialog.lyt resource exists (0x1D), fall back to the embedded subobject's first virtual call when it does not, then mark ready (0x1E). */ extern "C" void initDialogLayout(void *dialogObj) {
    /* Initialize dialog/layout state: mark active, test/load mc_dialog.lyt, invoke subobject slot 0 if missing, then mark ready. */
    unsigned char layoutLoaded;
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
    };
    *(unsigned char *)((char *)dialogObj + 0x1C) = 1;
    layoutLoaded = ((int (*)(void *))fn_8012C33C)(lbl_8034308C);
    *(unsigned char *)((char *)dialogObj + 0x1D) = layoutLoaded;
    if (layoutLoaded == 0) {
        ((Dummy *)((char *)dialogObj + 4))->f0();
    }
    *(unsigned char *)((char *)dialogObj + 0x1E) = 1;
}
#pragma cplusplus reset

#pragma cplusplus on
/* Close/deactivate this UI/dialog object: clear active flag (offset 0x1C),
 * if the layout/subobject was not successfully loaded (0x1D == 0) invoke
 * virtual slot 1 on the embedded subobject at offset +4, then notify the
 * UI system (playUiSound) with reason 4. */
/* Close the dialog: clear its active flag (0x1C), call the embedded subobject's slot 1 when the layout resource never loaded (0x1D == 0), then notify the UI system with sound reason 4. */ extern "C" void closeDialogLayout(void *dialogObj) {
    unsigned char layoutLoaded;

    *(unsigned char *)((char *)dialogObj + 0x1C) = 0;
    layoutLoaded = *(unsigned char *)((char *)dialogObj + 0x1D);
    if (layoutLoaded == 0) {
        struct VSubobject {
            virtual void f0();
            virtual void f1();
            virtual void f2();
            virtual void f3();
        };
        ((VSubobject *)((char *)dialogObj + 4))->f1();
    }
    playUiSound(4);
}

#pragma push
#pragma opt_unroll_loops on
extern "C" void fn_80245D74(void *arg0, void *arg1) {
    struct State {
        void *p1C;
        unsigned int pad2C;
        unsigned pad20;
        unsigned int pad24;
        int pad28;
        unsigned int i30;
        unsigned char c34;
        unsigned char c35;
    };
    struct Frame {
        unsigned int args[5];
        struct State state;
        int buf[8];
        unsigned int cfg[65];
    };
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
        virtual void f4();
    };
    register void *a0 = arg0;
    register void *a1 = arg1;
    char *base = (char *)mcStatusDesc;
    struct Frame frame;
    unsigned count;
    register int i;
    register char *name1;
    char *name2;
    long len1;
    unsigned long len2;
    int *s;
    int *d;
    register unsigned char temp;
    int temp2;
    temp = *(unsigned char *)((char *)a0 + 0x1D);
    if (temp == 0) {
        ((struct Dummy *)((char *)a0 + 4))->f2();
        return;
    }
    s = (int *)a1;
    d = &frame.buf[0];
    {
        struct Pair8 {
            int a;
            int b;
        };
        int n = s[5];
        i = 0;
        *(void **)((char *)a0 + 0x20) = a1;
#pragma unroll 8
        for (; i < n; i++) {
            ((struct Pair8 *)frame.buf)[i] = ((struct Pair8 *)a1)[3 + i];
        }
#pragma unroll 8
        for (; i < 4; i++) {
            ((struct Pair8 *)frame.buf)[i].a = 0;
            ((struct Pair8 *)frame.buf)[i].b = 0;
        }
    }
    temp2 = ((int *)a1)[2];
    frame.state.p1C = (void *)lbl_80343148;
    frame.state.c34 = 1;
    frame.state.i30 = 0;
    frame.state.c35 = 1;
    if (temp2) {
        frame.state.c35 = 0;
    }
    frame.cfg[1] = 5;
    frame.cfg[2] = (unsigned int)&frame.state.p1C;
    frame.cfg[3] = 0;
    frame.cfg[4] = 0;
    frame.cfg[0] = (unsigned int)&lbl_8055BE68;
    frame.cfg[7] = (unsigned int)&syncActiveWindowGroups;
    frame.cfg[5] = (unsigned int)&lbl_8055BAC0;
    frame.cfg[8] = 0;
    frame.cfg[6] = 8;
    name1 = *(char **)a1;
    frame.cfg[9] = 0;
    len1 = strlen(name1);
    frame.cfg[13] = (unsigned int)len1;
    frame.cfg[11] = 3;
    frame.cfg[10] = (unsigned int)&lbl_8055BE70;
    frame.cfg[12] = (unsigned int)name1;
    frame.cfg[14] = 0;
    name2 = *(char **)((char *)a1 + 4);
    len2 = strlen(name2);
    frame.cfg[18] = (unsigned int)len2;
    frame.cfg[15] = (unsigned int)&lbl_8055BE78;
    frame.cfg[17] = (unsigned int)name2;
    frame.cfg[16] = 3;
    frame.cfg[19] = 0;
    frame.cfg[20] = (unsigned int)(base + 0xDC);
    frame.cfg[25] = (unsigned int)(base + 0xDC);
    frame.cfg[21] = 0;
    frame.cfg[22] = 0;
    frame.cfg[23] = (unsigned int)frame.buf[1];
    frame.cfg[24] = 0;
    frame.cfg[26] = 3;
    frame.cfg[27] = (unsigned int)frame.buf[0];
    frame.cfg[28] = 0;
    frame.cfg[29] = 0;
    frame.cfg[31] = 0;
    frame.cfg[30] = (unsigned int)(base + 0xE8);
    frame.cfg[32] = 0;
    frame.cfg[33] = (unsigned int)frame.buf[3];
    frame.cfg[34] = 0;
    frame.cfg[36] = 3;
    frame.cfg[35] = (unsigned int)(base + 0xE8);
    frame.cfg[37] = (unsigned int)frame.buf[2];
    frame.cfg[38] = 0;
    frame.cfg[39] = 0;
    frame.cfg[41] = 0;
    frame.cfg[40] = (unsigned int)(base + 0xF4);
    frame.cfg[42] = 0;
    frame.cfg[43] = (unsigned int)frame.buf[5];
    frame.cfg[44] = 0;
    frame.cfg[46] = 3;
    frame.cfg[45] = (unsigned int)(base + 0xF4);
    frame.cfg[47] = (unsigned int)frame.buf[4];
    frame.cfg[48] = 0;
    frame.cfg[49] = 0;
    frame.cfg[51] = 0;
    frame.cfg[50] = (unsigned int)(base + 0x100);
    frame.cfg[52] = 0;
    frame.cfg[53] = (unsigned int)frame.buf[7];
    frame.cfg[54] = 0;
    frame.cfg[56] = 3;
    frame.cfg[55] = (unsigned int)(base + 0x100);
    frame.cfg[57] = (unsigned int)frame.buf[6];
    frame.cfg[58] = 0;
    frame.cfg[59] = 0;
    frame.cfg[60] = (unsigned int)lbl_80498890[0];
    frame.cfg[61] = (unsigned int)lbl_80498890[1];
    frame.cfg[62] = (unsigned int)lbl_80498890[2];
    frame.cfg[63] = (unsigned int)lbl_80498890[3];
    frame.cfg[64] = (unsigned int)lbl_80498890[4];
    frame.args[0] = (unsigned int)lbl_802FA364[0];
    frame.args[1] = (unsigned int)lbl_802FA364[1];
    frame.args[2] = (unsigned int)lbl_802FA364[2];
    frame.args[3] = (unsigned int)lbl_802FA364[3];
    frame.args[4] = (unsigned int)lbl_802FA364[4];
    {
        int id = ((int *)a1)[2];
        frame.args[0] = (int)id ? (unsigned int)id : (unsigned int)(base + 0xCC);
    }
    frame.args[1] = (unsigned int)&frame.cfg[0];
    requestSpeakerRefreshSkip();
    if (((int *)a1)[2]) {
        playUiSound(5);
    }
    runDescriptorUiFlow((int *)frame.args, -999, -999, 1);
    *(void **)((char *)a0 + 0x20) = 0;
}
#pragma pop

#pragma cplusplus reset
int fn_802461D0(int object, int deleteFlag) {
    /* CodeWarrior deleting-destructor helper: free the object with MemFree when deleting, then return it. */
    if (object != 0 && deleteFlag > 0) {
        fn_80128668((void *)object);
    }
    return object;
}

/* Refresh the memory-card status screen: clear its mode byte at +0x1E, show the active window groups (0..groupCount-1), disable and hide the remaining groups up to four, then apply the configured menu index. */ void syncActiveWindowGroups(void) {
    /* Reset the flag at +0x1E, then update slots 0..activeCount-1 and disable remaining slots up to 3,
       finally apply the value at +0x10 from the same data block. */
    int groupCount;
    int groupIndex;
    int zero;

    zero = 0;
    *((char *)gSaveInterface + 0x1E) = (char)zero;
    groupIndex = 0;
    groupCount = *(int *)((char *)*(void **)((char *)gSaveInterface + 0x20) + 0x14);
    while (groupIndex < groupCount) {
        showActiveWindowGroup(groupIndex);
        groupIndex++;
    }
    while (groupCount < 4) {
        disableActiveWindowGroup(groupCount);
        hideActiveWindowGroup(groupCount);
        groupCount++;
    }
    setActiveWindowMenuIndex(*(int *)((char *)*(void **)((char *)gSaveInterface + 0x20) + 0x10));
}

extern int ArtSetGet(void *);
extern int requestSpeakerRefreshSkip(int, int, int, int, void *, int, int, int);
extern int runDescriptorUiFlow(int *, int, int, int);
extern int strlen(const char *);
extern char lbl_803430CC[];
extern char lbl_803430D8[];
__declspec(section ".sdata") extern void *lbl_8055BE70;
__declspec(section ".sdata") extern void *lbl_8055BE78;
extern int lbl_80498890[5];
extern int lbl_802FA350[5];
#pragma cplusplus on
#pragma small_data off
#pragma scheduling invalid_target
extern "C" void fn_802462A0(register void *arg0, register void *arg1) {
    struct Frame {
        unsigned int args[5];
        int pad;
        struct {
            void *object;
            int unused[4];
            int zero;
            float value;
            int result;
        } state;
        unsigned int config[20];
    };
    struct Dummy {
        virtual void f0();
        virtual void f1();
        virtual void f2();
        virtual void f3();
    };
    struct Frame frame;

    if (*(unsigned char *)((char *)arg0 + 0x1D) == 0) {
        ((Dummy *)((char *)arg0 + 4))->f3();
        return;
    }
    frame.state.value = *(float *)((char *)arg1 + 8);
    frame.state.object = &barWidgetVTable;
    frame.state.zero = 0;
    frame.state.result = ArtSetGet(&lbl_803430CC);

    frame.config[3] = strlen(*(char **)arg1);
    frame.config[1] = 3;
    frame.config[0] = (unsigned int)&lbl_8055BE70;
    frame.config[2] = *(int *)arg1;
    frame.config[4] = 0;

    frame.config[5] = (unsigned int)&lbl_8055BE78;
    frame.config[6] = 3;
    frame.config[7] = *(int *)((char *)arg1 + 4);
    frame.config[8] = strlen(*(char **)((char *)arg1 + 4));
    frame.config[9] = 0;

    frame.config[10] = (unsigned int)&lbl_803430D8;
    frame.config[11] = 5;
    frame.config[12] = (unsigned int)&frame.state;
    frame.config[13] = 0;
    frame.config[14] = 0;
    frame.config[15] = lbl_80498890[0];
    frame.config[16] = lbl_80498890[1];
    frame.config[17] = lbl_80498890[2];
    frame.config[18] = lbl_80498890[3];
    frame.config[19] = lbl_80498890[4];

    *(int *)((char *)arg0 + 0x24) = 0;
    frame.args[0] = lbl_802FA350[0];
    frame.args[1] = lbl_802FA350[1];
    frame.args[2] = lbl_802FA350[2];
    frame.args[3] = lbl_802FA350[3];
    frame.args[4] = lbl_802FA350[4];
    frame.args[1] = (unsigned int)&frame.config[0];

    requestSpeakerRefreshSkip(lbl_802FA350[4], lbl_802FA350[3], lbl_802FA350[2],
                lbl_802FA350[0], lbl_802FA350, lbl_80498890[1],
                lbl_80498890[0], 5);
    runDescriptorUiFlow((int *)frame.args, -0x3E7, -0x3E7, 1);
    frame.state.object = &barWidgetVTable;
    if (frame.state.result != 0)
        releaseArtSet(frame.state.result);
}
#pragma scheduling on
#pragma small_data on
#pragma cplusplus reset

#pragma small_data off
/* Destructor for the UI object using vtable barWidgetVTable: installs the vtable,
 * releases the owned resource handle at +0x1C, and optionally frees the object. */
/* Bar widget destructor: reinstall barWidgetVTable, release the owned image art set at +0x1C, and free the object when shouldDelete > 0. */ void *destroyBarWidget(void *object, int shouldDelete) {
#define UIWidget_vtable barWidgetVTable
#define UIWidget_releaseResource releaseArtSet
#define Mem_freeObject fn_80128668
    int ownedResource;

    if (object != 0) {
        ownedResource = *(int *)((char *)object + 0x1C);
        *(void **)object = &UIWidget_vtable;
        if (ownedResource != 0) {
            UIWidget_releaseResource(ownedResource);
        }
        if (shouldDelete > 0) {
            Mem_freeObject(object);
        }
    }
    return object;
#undef UIWidget_vtable
#undef UIWidget_releaseResource
#undef Mem_freeObject
}
#pragma small_data on

void fn_80246498(void *widget) {
    /* Set the active window's menu index from the widget's flag at +0x18: index 1 when clear, else 0. */
    setActiveWindowMenuIndex(*(unsigned char *)((char *)widget + 0x18) == 0);
}

void fn_802464A8(void *widget) {
    /* Clear the widget's direction-mode flag at +0x19, returning it to the normal selection/value path (see handleDirectionInputEvent). */
    *((signed char *)widget + 0x19) = 0;
}

extern int updateUiAnimationClock(int);
extern int suppressUiKeySound(void);
/* Widget input handler for the directional events 0x125-0x128.  With the widget's
 * direction-mode flag (+0x19) clear, 0x125/0x127 move the active window's menu
 * index to 0/1 and reset the UI animation clock; with the flag set, 0x126/0x128
 * do that instead.  Events that don't act just suppress the key sound.
 * Returns 1 when the event was handled, 0 otherwise. */
int handleDirectionInputEvent(void *widget, int eventId) {
    switch (eventId) {
    case 0x125:
        if (*(unsigned char *)((char *)widget + 0x19) == 0) {
            setActiveWindowMenuIndex(0); updateUiAnimationClock(0);
        } else suppressUiKeySound();
        goto done;
    case 0x127:
        if (*(unsigned char *)((char *)widget + 0x19) == 0) {
            setActiveWindowMenuIndex(1); updateUiAnimationClock(0);
        } else suppressUiKeySound();
        goto done;
    case 0x126:
        if (*(unsigned char *)((char *)widget + 0x19) != 0) {
            setActiveWindowMenuIndex(0); updateUiAnimationClock(0);
        } else suppressUiKeySound();
        goto done;
    case 0x128:
        if (*(unsigned char *)((char *)widget + 0x19) != 0) {
            setActiveWindowMenuIndex(1); updateUiAnimationClock(0);
        } else suppressUiKeySound();
        goto done;
    default: return 0;
    }
done:
    return 1;
}

/* Gauge widget: a horizontal progress bar whose Draw method is drawBarWidget
 * (vtable barWidgetVTable, dtor destroyBarWidget).  Only the fields the draw uses are
 * named here. */
struct BarWidget {
    void *vtable;  /* 0x00 */
    int x;         /* 0x04 bar box top-left, screen units (origin at screen centre, y up) */
    int y;         /* 0x08 */
    int width;     /* 0x0C bar box size */
    int height;    /* 0x10 */
    int pad14;     /* 0x14 */
    float fill;    /* 0x18 part of the bar to fill, 0.0 .. 1.0 */
    int image;     /* 0x1C bar image (see getArtPicture parts), 0 = plain rectangle */
};

/* Bar image pieces: two rows of three, the outer ones being fixed-width caps.
 * Row 0 (0,1,2) is the frame drawn over the full width, row 1 (3,4,5) the fill. */
#define BAR_PIECE_FRAME_LEFT 0
#define BAR_PIECE_FRAME_MID 1
#define BAR_PIECE_FRAME_RIGHT 2
#define BAR_PIECE_FILL_LEFT 3
#define BAR_PIECE_FILL_MID 4
#define BAR_PIECE_FILL_RIGHT 5

#define BAR_Z menuTextZero      /* depth the bar quads are drawn at, 0.0f */
#define BAR_TEX_V lbl_80563834  /* whole height of a piece's texture, 1.0f */
#define BAR_HALF lbl_80563844   /* 0.5f, for centring */

extern void screenToCentered(float *, float *, int, int);
extern void drawSolidRect(int, float, float, float, float, float);
extern float getPictureWidth(int, int);
extern float getPictureHeight(int, int);
extern void drawPicture(int, int, float, float, float);
extern void drawPictureScaled(int, int, int, float, float, float, float, float);
extern void fn_80235758(int, int, int, float, float, float, float, float, float, float, float);
#pragma push
#pragma processor 750
/* Draw the gauge.
 *
 * The bar has its top-left corner at (x, y) - the widget's position turned
 * into screen coordinates (origin at the middle of the screen, y upwards) -
 * and is nudged so that it sits in the middle of the widget's height box.
 * widget->fill (0.0 .. 1.0) says how much of its total width to show.
 *
 * With a bar image, that width is spent on the fill row's left cap, then on
 * the stretchable middle, then on the right cap; whichever piece the fill
 * stops inside is drawn showing only the covered part of its texture
 * (fn_80235758's u1 argument is the fraction to show).  The frame row is then
 * drawn over the whole bar at its natural size.  Without an image the fill is
 * just a plain rectangle of the widget's own box. */
/* Draw the gauge: center the bar in the widget box and draw the fill fraction using the image's left cap, stretchable middle and right cap, then overlay the frame; without an image, draw a plain filled rectangle. */ void drawBarWidget(struct BarWidget *widget) {
    float x, y, midX;
    float width, height, leftWidth, rightWidth, midWidth, totalWidth, barHeight, fillWidth, partWidth;
    int image;

    screenToCentered(&x, &y, widget->x, widget->y);
    width = (float)widget->width;
    height = (float)widget->height;
    image = widget->image;
    if (image) {
        /* the caps keep their width; the middle takes the rest of the box */
        leftWidth = getPictureWidth(image, BAR_PIECE_FRAME_LEFT);
        rightWidth = getPictureWidth(widget->image, BAR_PIECE_FRAME_RIGHT);
        midWidth = (width-leftWidth)-rightWidth;
        totalWidth = rightWidth+(leftWidth+midWidth);
        barHeight = getPictureHeight(widget->image, BAR_PIECE_FRAME_LEFT);
        x = (x + BAR_HALF*width) - BAR_HALF*totalWidth;
        y = (y + BAR_HALF*height) - BAR_HALF*barHeight;
        fillWidth = totalWidth * widget->fill;

        if (fillWidth < leftWidth) {
            /* stops inside the left cap: show only that much of it */
            fn_80235758(widget->image, BAR_PIECE_FILL_LEFT, -1, x, y, fillWidth, barHeight, BAR_Z, BAR_Z, fillWidth/leftWidth, BAR_TEX_V);
        } else if (fillWidth < leftWidth+midWidth) {
            /* covers the left cap and part of the middle */
            drawPicture(widget->image, BAR_PIECE_FILL_LEFT, x, y, BAR_Z);
            partWidth = fillWidth-leftWidth;
            fn_80235758(widget->image, BAR_PIECE_FILL_MID, -1, x+leftWidth, y, partWidth, barHeight, BAR_Z, BAR_Z, partWidth/midWidth, BAR_TEX_V);
        } else {
            /* covers the middle too, and eats into the right cap */
            drawPicture(widget->image, BAR_PIECE_FILL_LEFT, x, y, BAR_Z);
            drawPictureScaled(widget->image, BAR_PIECE_FILL_MID, -1, x+leftWidth, y, BAR_Z, midWidth, barHeight);
            midX = x+leftWidth;
            partWidth = (fillWidth-leftWidth)-midWidth;
            fn_80235758(widget->image, BAR_PIECE_FILL_RIGHT, -1, midWidth+midX, y, partWidth, barHeight, BAR_Z, BAR_Z, partWidth/rightWidth, BAR_TEX_V);
        }

        /* frame over the full width */
        drawPicture(widget->image, BAR_PIECE_FRAME_LEFT, x, y, BAR_Z);
        drawPictureScaled(widget->image, BAR_PIECE_FRAME_MID, -1, x+leftWidth, y, BAR_Z, midWidth, barHeight);
        drawPicture(widget->image, BAR_PIECE_FRAME_RIGHT, midWidth+(x+leftWidth), y, BAR_Z);
    } else {
        drawSolidRect(-1, x, y, x+width* widget->fill, y-height, BAR_Z);
    }
}
#pragma pop
extern int getActiveControllerIndex(void);
extern int copyPadStateRecord(void *, int);
extern int openMessageDialog(const char *, const char *);
extern char sWirelessWarningTitle[];
extern char sWirelessWarningMessage[];
/* Warn the user if any connected controller is wireless: with no controller
 * focused (active index -1) all four slots are checked, otherwise just the
 * focused one.  The wireless bit is bit 0 of the pad record word copied to
 * dst+0x50, then the "Wireless Warning" dialog is opened. */
void warnIfWirelessController(void) {
    unsigned char padStatus[0xD0];
    int isWireless;
    int slot;
    int activeSlot;

    activeSlot = getActiveControllerIndex();
    isWireless = 0;
    if (activeSlot == -1) {
        slot = 0;
        do {
            if (copyPadStateRecord(padStatus + 0x64, slot) != 0 && (*(unsigned int *)(padStatus + 0xB4) & 1) != 0) {
                isWireless = 1;
            }
            slot++;
        } while (slot < 4);
    } else if (copyPadStateRecord(padStatus, activeSlot) != 0 && (*(unsigned int *)(padStatus + 0x50) & 1) != 0) {
        isWireless = 1;
    }
    if (isWireless != 0) {
        openMessageDialog(sWirelessWarningTitle, sWirelessWarningMessage);
    }
}

