#include "GameSpyHandler.h"

void GameSpyHandler::Install()
{
    if (!HookConfig::GetBool("Network", "UseCustomServer", true))
        return;

    const char* host = HookConfig::GetString("Network", "ServerHost", "spynode.net");

    static char msFormat[128];
    static char masterFormat[128];
    static char natneg1[128];
    static char natneg2[128];

    snprintf(msFormat, sizeof(msFormat), "%%s.ms%%d.%s", host);
    snprintf(masterFormat, sizeof(masterFormat), "%%s.master.%s", host);
    snprintf(natneg1, sizeof(natneg1), "natneg1.%s", host);
    snprintf(natneg2, sizeof(natneg2), "natneg2.%s", host);

    mem::write<uint32_t>(0x5534CA, (uint32_t)(uintptr_t)msFormat);
    mem::write<uint32_t>(0x556C39, (uint32_t)(uintptr_t)masterFormat);
    mem::write<uint32_t>(0x6738A0, (uint32_t)(uintptr_t)natneg1);
    mem::write<uint32_t>(0x6738A4, (uint32_t)(uintptr_t)natneg2);
}
