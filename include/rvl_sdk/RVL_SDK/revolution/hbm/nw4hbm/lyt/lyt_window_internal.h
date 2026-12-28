#ifndef LYT_WINDOW_INTERNAL_H
#define LYT_WINDOW_INTERNAL_H

// Private helper type shared by the nw4hbm::lyt::Window border-drawing code
// (lyt_window.cpp and lyt_window_2.cpp): one texture-flip table entry.
struct TextureFlipInfo {
    /* 0x00 */ u8 coords[4][2];
    /* 0x08 */ u8 idx[2];
}; // size = 0x0A

#endif
