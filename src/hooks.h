#pragma once

#include "aml-psdk/renderware/RpClump.h"
#include "mod/logger.h"

#include "aml-psdk/game_sa/plugin.h"
#include "aml-psdk/gta_base/Vector.h"
//#include "rw/rwcore.h"
//#include "rw/rpworld.h"
//#include "rw/rphanim.h"
#include "aml-psdk/game_sa/Events.h"
#include "aml-psdk/game_sa/other/TextureDatabase.h"

// RwFrame* (*RwFrameCreate)();
// void (*RwFrameDestroy)(RwFrame*);
// void (*RwFrameTransform)(RwFrame*, RwMatrix*, RwOpCombineType);
// void (*RwFrameTranslate)(RwFrame*, CVector*, RwOpCombineType);
// void (*RwFrameScale)(RwFrame*, CVector*, RwOpCombineType);
// void (*RwFrameRotate)(RwFrame*, CVector*, float, RwOpCombineType);
// void (*RwFrameUpdateObjects)(RwFrame*);

// RpAtomic* (*GetFirstAtomic)(RpClump*);
// void (*RpAtomicSetFrame)(RpAtomic*, RwFrame*);
// void (*RpAtomicDestroy)(RpAtomic*);
// RpAtomic* (*RpAtomicClone)(RpAtomic*);

// void (*RpClumpDestroy)(RpClump*);
// void (*RpClumpRender)(RpClump*);
// RpClump* (*RpClumpStreamRead)(RwStream*);

// void (*RpClumpForAllAtomics)(RpClump*, RpAtomic*(*)(RpAtomic*, void*), void*);
// void (*RpGeometryForAllMaterials)(RpGeometry*, RpMaterial*(*)(RpMaterial*, void*), void*);

struct RpHAnimHierarchy;

inline RpHAnimHierarchy* (*GetAnimHierarchyFromSkinClump)(RpClump*);
inline int (*RpHAnimIDGetIndex)(RpHAnimHierarchy*, int);
inline void (*RwV3dTransformPoints)(RwV3d*, RwV3d*, int, RwMatrix*);

inline int (*FindTxdSlot)(const char*);
inline int (*AddTxdSlot)(const char*, const char*, bool);
inline bool (*LoadTxd)(int, const char*);
inline void (*TxdSlotAddRef)(int);
inline void (*SetCurrentTxd)(int, const char*);
inline void (*PopCurrentTxd)();

inline uintptr_t pGTASA;
inline void* hGTASA;

inline void DoHooks()
{
    logger->Info("Hooking...");

    pGTASA = aml->GetLib("libGTASA.so");
    hGTASA = aml->GetLibHandle("libGTASA.so");

    // // RwFrame
    // SET_TO(RwFrameCreate, aml->GetSym(hGTASA, "_Z13RwFrameCreatev"));
    // SET_TO(RwFrameDestroy, aml->GetSym(hGTASA, "_Z14RwFrameDestroyP7RwFrame"));
    // SET_TO(RwFrameTransform, aml->GetSym(hGTASA, "_Z16RwFrameTransformP7RwFramePK11RwMatrixTag15RwOpCombineType"));
    // SET_TO(RwFrameTranslate, aml->GetSym(hGTASA, "_Z16RwFrameTranslateP7RwFramePK5RwV3d15RwOpCombineType"));
    // SET_TO(RwFrameScale, aml->GetSym(hGTASA, "_Z12RwFrameScaleP7RwFramePK5RwV3d15RwOpCombineType"));
    // SET_TO(RwFrameRotate, aml->GetSym(hGTASA, "_Z13RwFrameRotateP7RwFramePK5RwV3df15RwOpCombineType"));
    // SET_TO(RwFrameUpdateObjects, aml->GetSym(hGTASA, "_Z20RwFrameUpdateObjectsP7RwFrame"));
    
    // // RpAtomic
    // SET_TO(GetFirstAtomic, aml->GetSym(hGTASA, "_Z14GetFirstAtomicP7RpClump"));
    // SET_TO(RpAtomicSetFrame, aml->GetSym(hGTASA, "_Z16RpAtomicSetFrameP8RpAtomicP7RwFrame"));
    // SET_TO(RpAtomicDestroy, aml->GetSym(hGTASA, "_Z15RpAtomicDestroyP8RpAtomic"));
    // SET_TO(RpAtomicClone, aml->GetSym(hGTASA, "_Z13RpAtomicCloneP8RpAtomic"));
    
    // // RpClump
    // SET_TO(RpClumpDestroy, aml->GetSym(hGTASA, "_Z14RpClumpDestroyP7RpClump"));
    // SET_TO(RpClumpRender, aml->GetSym(hGTASA, "_Z13RpClumpRenderP7RpClump"));
    // SET_TO(RpClumpStreamRead, aml->GetSym(hGTASA, "_Z17RpClumpStreamReadP8RwStream"));
    // SET_TO(RpClumpForAllAtomics, aml->GetSym(hGTASA, "_Z20RpClumpForAllAtomicsP7RpClumpPFP8RpAtomicS2_PvES3_"));
    
    // // RpGeometry
    // SET_TO(RpGeometryForAllMaterials, aml->GetSym(hGTASA, "_Z25RpGeometryForAllMaterialsP10RpGeometryPFP10RpMaterialS2_PvES3_"));
    
    // // RpHAnimHierarchy
    SET_TO(GetAnimHierarchyFromSkinClump, aml->GetSym(hGTASA, "_Z29GetAnimHierarchyFromSkinClumpP7RpClump"));
    SET_TO(RpHAnimIDGetIndex, aml->GetSym(hGTASA, "_Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi"));
    SET_TO(RwV3dTransformPoints, aml->GetSym(hGTASA, "_Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag"));
    
    // // TxdStore
    SET_TO(FindTxdSlot, aml->GetSym(hGTASA, "_ZN9CTxdStore11FindTxdSlotEPKc"));
    SET_TO(AddTxdSlot, aml->GetSym(hGTASA, "_ZN9CTxdStore10AddTxdSlotEPKcS1_b"));
    SET_TO(LoadTxd, aml->GetSym(hGTASA, "_ZN9CTxdStore7LoadTxdEiPKc"));
    SET_TO(TxdSlotAddRef, aml->GetSym(hGTASA, "_ZN9CTxdStore6AddRefEi"));
    SET_TO(SetCurrentTxd, aml->GetSym(hGTASA, "_ZN9CTxdStore13SetCurrentTxdEiPKc"));
    SET_TO(PopCurrentTxd, aml->GetSym(hGTASA, "_ZN9CTxdStore13PopCurrentTxdEv"));

    logger->Info("Hook OK!");
}