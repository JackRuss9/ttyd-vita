/* What the Vita's own code (vita/src) and Paper Cut's say to each other. */
#ifndef TTYD_VITA_PORT_H
#define TTYD_VITA_PORT_H
#include <dolphin/pad.h>
void portVitaFrameBegin(void); /* vi_pc.c: a frame's work starts, */
void portVitaFrameEnd(void);   /* and is done */
void portVitaReadPad(PADStatus* status); /* pad_pc.c: the console's own controller, port 1 */
#endif
