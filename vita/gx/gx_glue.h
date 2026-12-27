/* The game's frames and the GX of Aurora (gx_aurora.cpp), called by vi_pc.c. */
#ifndef TTYD_GX_GLUE_H
#define TTYD_GX_GLUE_H
#ifdef __cplusplus
extern "C" {
#endif
int portGxStart(int argc, char** argv); /* before the game's first GX call; 0 when the picture started */
void portGxFrameEnd(void);              /* the frame drawn so far is shown */
void portGxFrameBegin(void);            /* the next one can be drawn */
void portGxCopyNow(void);
void portGxForgetTextures(void);         /* those of maps gone are not kept */
void portGxDrain(void);                 /* everything sent to GX so far has read the memory it needs */
void portGxVIConfigure(const void* renderMode);
void portGxAliasCopy(const void* src, const void* dest);
#ifdef __cplusplus
}
#endif
#endif
