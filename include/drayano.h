#ifndef POKEHEARTGOLD_DRAYANO_H
#define POKEHEARTGOLD_DRAYANO_H
// Drayano build: anti-piracy checks always report a clean retail environment
// (source-level equivalent of Drayano's runtime ds_protect / FieldMap_Init patches).
#include "dsprot.h"
#undef DSProt_DetectFlashcart
#define DSProt_DetectFlashcart(cb)    ((void)(cb), 0)
#define DSProt_DetectNotFlashcart(cb) ((void)(cb), 1)
#define DSProt_DetectEmulator(cb)     ((void)(cb), 0)
#define DSProt_DetectNotEmulator(cb)  ((void)(cb), 1)
#define DSProt_DetectDummy(cb)        ((void)(cb), 0)
#define DSProt_DetectNotDummy(cb)     ((void)(cb), 1)
#endif
