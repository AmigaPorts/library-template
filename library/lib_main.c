/* mylib.library: RomTag, Init, Open, Close and Expunge.
 *
 * One copy of the code and data serves every opener. The only writable data is SysBase,
 * set in LibInit() before anyone can call in. The entry points and their table are
 * generated from the SFD. */
#include <exec/types.h>
#include <exec/resident.h>
#include <exec/libraries.h>
#include <exec/execbase.h>
#include <dos/dos.h>
#include <proto/exec.h>

#include "gateproto.h"
#include "version.h"

struct ExecBase *SysBase;

struct MyLibBaseStruct {
    struct Library lib;
    BPTR seglist;
};

static const char libName[] = "mylib.library";
static const char libId[] = LIB_IDSTRING;
/* For the Version command, which looks for the tag. */
static const char verTag[] __attribute__((used)) = "$VER: " LIB_IDSTRING;

/* Open, Close and Expunge are called under Forbid() and must not Wait(). If
 * the library needs others, open them in LibInit() and close them in LibExpunge(). */

static struct Library *LibOpen(struct MyLibBaseStruct *base __asm("a6"))
{
    base->lib.lib_OpenCnt++;
    base->lib.lib_Flags &= ~LIBF_DELEXP;
    return &base->lib;
}

static void freeBase(struct MyLibBaseStruct *base)
{
    FreeMem((char *)base - base->lib.lib_NegSize,
            base->lib.lib_NegSize + base->lib.lib_PosSize);
}

static BPTR LibExpunge(struct MyLibBaseStruct *base __asm("a6"))
{
    BPTR seg;
    if (base->lib.lib_OpenCnt) {
        base->lib.lib_Flags |= LIBF_DELEXP;
        return 0;
    }
    seg = base->seglist;
    Remove(&base->lib.lib_Node);
    freeBase(base);
    return seg;
}

static BPTR LibClose(struct MyLibBaseStruct *base __asm("a6"))
{
    if (--base->lib.lib_OpenCnt == 0 && (base->lib.lib_Flags & LIBF_DELEXP))
        return LibExpunge(base);
    return 0;
}

static ULONG LibReserved(void) { return 0; }

/* This file is always compiled for the 68000, so that the 68020 build can refuse
 * to open there instead of crashing. */
static struct Library *LibInit(struct MyLibBaseStruct *base __asm("d0"),
                               BPTR seg __asm("a0"),
                               struct ExecBase *sys __asm("a6"))
{
    SysBase = sys;
#ifdef NEEDS_68020
    if (!(sys->AttnFlags & AFF_68020)) {
        freeBase(base);
        return NULL;
    }
#endif
    base->seglist = seg;
    base->lib.lib_Node.ln_Type = NT_LIBRARY;
    base->lib.lib_Node.ln_Name = (char *)libName;
    base->lib.lib_Flags = LIBF_SUMUSED | LIBF_CHANGED;
    base->lib.lib_Version = LIB_VERSION;
    base->lib.lib_Revision = LIB_REVISION;
    base->lib.lib_IdString = (APTR)libId;
    return &base->lib;
}

static const CONST_APTR vectors[] = {
    (APTR)LibOpen, (APTR)LibClose, (APTR)LibExpunge, (APTR)LibReserved,
#include "functable.inc"
    (APTR)-1
};

/* RTF_AUTOINIT: data size, function table, data initialisation (none), init. */
static const APTR initTable[4] = {
    (APTR)sizeof(struct MyLibBaseStruct), (APTR)vectors, NULL, (APTR)LibInit
};

/* rt_Version must be the real version: ramlib checks it before the init. */
const struct Resident romTag __attribute__((used)) = {
    RTC_MATCHWORD, (struct Resident *)&romTag, (APTR)(&romTag + 1),
    RTF_AUTOINIT, LIB_VERSION, NT_LIBRARY, 0,
    (char *)libName, (char *)libId, (APTR)initTable
};
