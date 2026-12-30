/* The maps' meshes. A map sends its polygons as thousands of display lists of a few vertices, one call each, every frame
 * (2,000 to 8,000; about 12 us each on the console). The lists of a mesh are one after another in the file, so they go
 * as one; and on the Vita each mesh is kept in the graphics chip's memory, as The Wind Waker's rooms are there
 * (tww-vita's prepared shapes): drawing it is one short message and its vertices are not touched again. */
#include <dolphin/gx.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "driver/mapdrv.h"
#include "gx_glue.h"
#include "port/gx_arrays.h"

unsigned gMeshCounts[4]; /* meshes kept, left out, calls, calls of kept ones */

#ifdef __vita__
void aurora_vita_register_prepared_shape(const void* owner, const u8* list, u32 size, u32 stride, unsigned mode);
void aurora_vita_unregister_prepared_shapes(const void* owner);
void aurora_vita_prepare_world_shape(const void* list, const void* positions, const GXVtxDescList* desc,
                                     const GXVtxAttrFmtList* formats);
_Bool aurora_vita_register_room_arrays(const void* owner, const void* const* sources, const u32* sizes, u32 mode);
void aurora_vita_unregister_room_arrays(const void* owner);

enum { WORLD = 3, SLOTS = 8192 };
static const void* sSeen[SLOTS];
static unsigned sSeenCount;
static const void* sArrays[8];
static const char kOwner = 0;
static int sOn = -1;

static u32 arraySize(const void* data, u32 stride) { /* as portGXSetArraySized gives it */
    unsigned size = 0;
    int le = 1;
    portGXArrayInfo(data, &size, &le);
    return size > stride * 0x10000u ? stride * 0x10000u : size;
}

static void keepArrays(const MapVcdTable* vcd) {
    const void* src[12];
    u32 sizes[12];
    unsigned i, slot;
    for (slot = 0; slot < 8; slot++) {
        if (sArrays[slot] == vcd->positions->data) {
            return;
        }
        if (sArrays[slot] == NULL) {
            break;
        }
    }
    if (slot == 8) {
        return;
    }
    sArrays[slot] = vcd->positions->data;
    memset(src, 0, sizeof src);
    memset(sizes, 0, sizeof sizes);
    src[0] = vcd->positions->data;
    sizes[0] = arraySize(src[0], 6);
    if (vcd->normals != NULL) {
        src[1] = vcd->normals->data;
        sizes[1] = arraySize(src[1], 3);
    }
    if (vcd->colors[0] != NULL) {
        src[2] = vcd->colors[0]->data;
        sizes[2] = arraySize(src[2], 4);
    }
    for (i = 0; i < 8; i++) {
        if (vcd->texCoords[i] != NULL) {
            src[4 + i] = vcd->texCoords[i]->data;
            sizes[4 + i] = arraySize(src[4 + i], 4);
        }
    }
    if (!aurora_vita_register_room_arrays(&kOwner, src, sizes, WORLD)) {
        printf("[mesh] the arrays of a map did not fit\n");
    }
}

/* the mesh in the chip's memory, the first time it is drawn */
static void keep(const void* list, u32 bytes, u32 mask, const MapVcdTable* vcd) {
    GXVtxDescList desc[14];
    GXVtxAttrFmtList fmt[14];
    unsigned n = 0, i, h = ((u32)list >> 5) * 2654435761u >> 19;
    while (sSeen[h] != NULL) {
        if (sSeen[h] == list) {
            gMeshCounts[3]++;
            return;
        }
        h = (h + 1) & (SLOTS - 1);
    }
    if (sSeenCount >= SLOTS / 2) {
        return;
    }
    sSeen[h] = list;
    sSeenCount++;
    if (mask & 8) { /* (two colours: the second one's array is what is bound) */
        gMeshCounts[1]++;
        return;
    }
    keepArrays(vcd);
#define ATTR(a, c, t, f) (desc[n].attr = (a), desc[n].type = GX_INDEX16, fmt[n].attr = (a), fmt[n].cnt = (c), \
                          fmt[n].type = (t), fmt[n].frac = (f), n++)
    ATTR(GX_VA_POS, GX_POS_XYZ, GX_S16, (u8)vcd->posFrac);
    ATTR(GX_VA_NRM, GX_NRM_XYZ, GX_S8, 6);
    if (mask & 4) {
        ATTR(GX_VA_CLR0, GX_CLR_RGBA, GX_RGBA8, 0);
    }
    for (i = 0; i < 8 && (mask & (1u << (i + 4))); i++) {
        ATTR(GX_VA_TEX0 + i, GX_TEX_ST, GX_S16, (u8)vcd->texFrac[i]);
    }
#undef ATTR
    desc[n].attr = GX_VA_NULL;
    desc[n].type = GX_NONE;
    fmt[n].attr = GX_VA_NULL;
    aurora_vita_register_prepared_shape(&kOwner, (const u8*)list, bytes, n * 2, WORLD);
    aurora_vita_prepare_world_shape(list, vcd->positions->data, desc, fmt);
    gMeshCounts[0]++;
}
#endif

/* The maps' files move, are let go or are read: what was kept of them is not valid any more. */
unsigned gPortGxMapGen = 1; /* grows with it (mapdrv.c keeps texture objects) */
void mapRememberForget(void); /* mapdrv.c */
void portGxMapsChanged(void) {
    mapRememberForget();
    gPortGxMapGen++;
#ifdef __vita__
    if (sSeenCount != 0) {
        aurora_vita_unregister_prepared_shapes(&kOwner);
        aurora_vita_unregister_room_arrays(&kOwner);
        printf("[mesh] %u meshes let go (%u left out)\n", gMeshCounts[0], gMeshCounts[1]);
        memset(sSeen, 0, sizeof sSeen);
        memset(sArrays, 0, sizeof sArrays);
        sSeenCount = 0;
        gMeshCounts[0] = gMeshCounts[1] = 0;
    }
#endif
    portGxForgetTextures();
}

static void send(const void* list, u32 bytes, u32 mask, const MapVcdTable* vcd) {
    gMeshCounts[2]++;
#ifdef __vita__
    if (sOn < 0) {
        sOn = getenv("TTYD_NO_MESHES") == NULL;
    }
    if (sOn) {
        keep(list, bytes, mask, vcd);
    }
#else
    (void)mask, (void)vcd;
#endif
    GXCallDisplayList(list, bytes);
}

/* every packed list of a mesh (mapSetPolygonVtxDesc has set its formats and arrays) */
void portGxMesh(const MapFileMesh* mesh) {
    const PackedDisplayList* l = mesh->displayLists.packedLists;
    const s32 count = mesh->displayListCount;
    s32 j = 0;
    while (j < count) {
        const u8* first = (const u8*)l[j].offset;
        u32 bytes = l[j].size;
        for (j++; j < count && (const u8*)l[j].offset == first + bytes && bytes < 0x40000; j++) {
            bytes += l[j].size;
        }
        send(first, bytes, mesh->elementMask, mesh->vcdTable);
    }
}

/* a mesh that will be drawn, in the chip's memory already: while the screen is still dark, and not as each comes in sight */
void portGxMeshReady(const MapFileMesh* mesh) {
#ifdef __vita__
    const PackedDisplayList* l = mesh->displayLists.packedLists;
    const s32 count = mesh->displayListCount;
    s32 j = 0;
    if (sOn < 0) {
        sOn = getenv("TTYD_NO_MESHES") == NULL;
    }
    while (sOn && j < count) { /* (cut as portGxMesh does) */
        const u8* first = (const u8*)l[j].offset;
        u32 bytes = l[j].size;
        for (j++; j < count && (const u8*)l[j].offset == first + bytes && bytes < 0x40000; j++) {
            bytes += l[j].size;
        }
        keep(first, bytes, mesh->elementMask, mesh->vcdTable);
    }
#else
    (void)mesh;
#endif
}

/* Parts of a map that stand still, with one material, as one mesh in the world's space (mapdrv.c, MAP BATCHES). meshes with
 * their places in the world; FALSE: draw them one by one. key is the batch's name. */
#ifdef __vita__
int aurora_ttyd_merge_shapes(const void* owner, const void* key, const void* const* lists, const f32 (*worlds)[12], u32 count);
void aurora_ttyd_draw_merged(const void* key);
void aurora_ttyd_unmerge_shapes(const void* const* keys, u32 count);
#endif
BOOL portGxMerge(const void* key, const MapFileMesh* const* meshes, const Mtx* const* places, s32 count) {
#ifdef __vita__
    enum { MOST = 512 };
    static const void* lists[MOST];
    static f32 worlds[MOST][12];
    s32 i, n = 0;
    if (sOn < 0) {
        sOn = getenv("TTYD_NO_MESHES") == NULL;
    }
    if (!sOn) {
        return FALSE;
    }
    for (i = 0; i < count; i++) {
        const PackedDisplayList* l = meshes[i]->displayLists.packedLists;
        const s32 packed = meshes[i]->displayListCount;
        s32 j = 0;
        while (j < packed) { /* (cut as portGxMesh does) */
            const u8* first = (const u8*)l[j].offset;
            u32 bytes = l[j].size;
            for (j++; j < packed && (const u8*)l[j].offset == first + bytes && bytes < 0x40000; j++) {
                bytes += l[j].size;
            }
            if (n >= MOST) {
                return FALSE;
            }
            keep(first, bytes, meshes[i]->elementMask, meshes[i]->vcdTable);
            lists[n] = first;
            memcpy(worlds[n++], *places[i], sizeof(Mtx));
        }
    }
    return aurora_ttyd_merge_shapes(&kOwner, key, lists, (const f32(*)[12])worlds, (u32)n);
#else
    (void)key, (void)meshes, (void)places, (void)count;
    return FALSE;
#endif
}
void portGxMerged(const void* key) {
#ifdef __vita__
    aurora_ttyd_draw_merged(key);
#else
    (void)key;
#endif
}
void portGxUnmerge(const void* const* keys, s32 count) { /* (the renderer has no more of them to draw) */
#ifdef __vita__
    aurora_ttyd_unmerge_shapes(keys, (u32)count);
#else
    (void)keys, (void)count;
#endif
}
