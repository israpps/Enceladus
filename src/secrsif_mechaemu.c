
#include <stdbool.h>
#include <tamtypes.h>
#include <string.h>
#include <kernel.h>
#include <sifrpc.h>
#include <loadfile.h>
#include <stdio.h>
#include "secrsif_mechaemu.h"

#include <stdint.h>
struct DownLoadFileParam
{
    int32_t port, slot;
    uint8_t buffer[0x400];

    int32_t result;
};


struct keyscontrol
{
    int newkey;//requested key (pass -1 to get the current key)
    int currentkey;//the key that remains enabled after function ends
};

struct authcardparams
{
    int ret; // 0: fail, 1: ok
    int ret2; // specific error code for failed step, usually: 0xAABB. where AA: main command, BB:subcommand that failed. | eg: 0xF00A means command 0xF0, subcmd 0x0A failed bc of key mismatch
    int port;
    int slot;
    int cnum;
};

#define MECHAEMU_RPC_IRX    (0x10245) // 0x10000 + `M` `E` `C` `H` `A` `E` `M` `U`
enum MECHAEMU_RPC_CMDS {
    SECRME_DOWNLOADFILE = 0,
    SECRME_CONTROLKEYS,
    SECRME_AUTHCARD,
};


#define DPRINTF(fmt, x...) printf(fmt, ##x)
#define CHECK_RPC_INIT() if (!rpc_initialized) {DPRINTF("ERROR: Cannot call %s if RPC server is not initialized\n", __FUNCTION__); return -2;}


static SifRpcClientData_t MechaEmuRPC;
static int rpc_initialized = false;


int mechaemu_init(void)
{
    int retries = 100;
    if (rpc_initialized)
        {return 0;}

    int E;
	while(retries--)
	{
		if((E = SifBindRpc(&MechaEmuRPC, MECHAEMU_RPC_IRX, 0)) < 0)
        {
            DPRINTF("Failed to bind RPC server for MECHAEMU (%d)\n", E);
			return SCE_EBINDMISS;
        }

		if(MechaEmuRPC.server != NULL)
			break;

		nopdelay();
	}

	rpc_initialized = retries;

	return (retries) ? 0 : ESRCH;
}

#define RPC_BUFPARAM(x) &x, sizeof(x)
int mechaemu_downloadfile(int port, int slot, void* KELFPointer)
{
    CHECK_RPC_INIT();

    struct DownLoadFileParam pkt;
    memset(&pkt, 0, sizeof(pkt));

    pkt.port = port;
    pkt.slot = slot;
    memcpy(pkt.buffer, KELFPointer, sizeof(pkt.buffer)); //put 1kilobyte of the KELF into the RPC

    if (SifCallRpc(&MechaEmuRPC, SECRME_DOWNLOADFILE, 0, RPC_BUFPARAM(pkt), RPC_BUFPARAM(pkt), NULL, NULL) < 0)
    {
        DPRINTF("%s: RPC ERROR\n", __FUNCTION__);
        return -SCE_ECALLMISS;
    }
    if (pkt.result) memcpy(KELFPointer, pkt.buffer, sizeof(pkt.buffer)); //copy back the kilobyte from RPC to the original pointer, kbit and kc changed
    return pkt.result;
}

int mechaemu_keychange(enum MGENUM KEY) {
    CHECK_RPC_INIT();
    struct keyscontrol pkt = {
        .newkey = KEY,
        .currentkey = 0,
    };

    if (SifCallRpc(&MechaEmuRPC, SECRME_CONTROLKEYS, 0, RPC_BUFPARAM(pkt), RPC_BUFPARAM(pkt), NULL, NULL) < 0)
    {
        DPRINTF("%s: RPC ERROR\n", __FUNCTION__);
        return -SCE_ECALLMISS;
    }
    return pkt.currentkey;
}

int mechaemu_authcard(int port, int slot, int cnum, int* ret2) {
    CHECK_RPC_INIT();
    struct authcardparams pkt = {
        .port = port,
        .slot = slot,
        .cnum = cnum,
        .ret2 = 0x00,
        .ret  = 0x00,
    };
    if (SifCallRpc(&MechaEmuRPC, SECRME_AUTHCARD, 0, RPC_BUFPARAM(pkt), RPC_BUFPARAM(pkt), NULL, NULL) < 0) {
        DPRINTF("%s: RPC ERROR\n", __FUNCTION__);
        return -SCE_ECALLMISS;
    }
    if (pkt.ret == 0) *ret2 = pkt.ret2;
    return pkt.ret;
}
