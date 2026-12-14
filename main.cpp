#include <mod/amlmod.h>
#include <mod/logger.h>
#include <stdlib.h>
#include <time.h>

MYMODCFG(net.mod.policemix, PoliceMix, 1.0, Usuario)

static const int kCops[4] = {596, 597, 598, 599};

static int  (*ChoosePoliceCarModel_orig)(unsigned int) = nullptr;
static void (*RequestModel)(int, int) = nullptr;

static int ChoosePoliceCarModel_hook(unsigned int ignoreLvpd1)
{
    int orig = ChoosePoliceCarModel_orig ? ChoosePoliceCarModel_orig(ignoreLvpd1) : 596;
    if (orig < 596 || orig > 599) return orig;
    if (RequestModel)
        for (int i = 0; i < 4; i++) RequestModel(kCops[i], 2);
    return kCops[rand() % 4];
}

ON_MOD_PRELOAD()
{
    logger->SetTag("PoliceMix");
}

ON_MOD_LOAD()
{
    srand((unsigned)time(nullptr));
    void* hGTASA = aml->GetLibHandle("libGTASA.so");
    if (!hGTASA) { logger->Error("No se encontro libGTASA.so"); return; }
    RequestModel = (void(*)(int,int))aml->GetSym(hGTASA, "_ZN10CStreaming12RequestModelEii");
    void* fn = aml->GetSym(hGTASA, "_ZN8CCarCtrl20ChoosePoliceCarModelEj");
    if (!fn) { logger->Error("No se encontro ChoosePoliceCarModel"); return; }
    aml->Hook(fn, (void*)ChoosePoliceCarModel_hook, (void**)&ChoosePoliceCarModel_orig);
    logger->Info("PoliceMix activo");
}
