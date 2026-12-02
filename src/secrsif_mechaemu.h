#ifndef SECRSIF_H
#define SECRSIF_H

#include <errno.h>
#ifdef __cplusplus
extern "C" {
#endif
    enum MGENUM {
        MGINT_INVALID = -1,
        MGINT_RETAIL,
        MGINT_DEVELOPER,
        MGINT_ARCADE,
        MGINT_PROTOTYPE,
        MGINT_ARCADE2,
    
        MGINT_COUNT,
    };

    extern int mechaemu_init(void);
    extern int mechaemu_downloadfile(int port, int slot, void* KELFPointer);   
    extern int mechaemu_authcard(int port, int slot, int cnum, int* ret2);
    extern int mechaemu_keychange(enum MGENUM KEY);

#ifdef __cplusplus
}
#endif

#endif