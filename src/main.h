#pragma once

#include <mod/amlmod.h>
#include <mod/logger.h>
#include <mod/config.h>

#include "vector"
#include "map"

#include "rw/rphanim.h"



//struct VisualObject;

// class PedData
// {
    // public:
    //     std::vector<VisualObject*> VisualObjects;
    // };
    
inline uintptr_t pGTASA;
inline void* hGTASA;

inline RpAtomic* (*GetFirstAtomic)(RpClump*);
inline RpHAnimHierarchy* (*GetAnimHierarchyFromSkinClump)(RpClump*);
inline int (*RpHAnimIDGetIndex)(RpHAnimHierarchy*, int);
inline void (*RwV3dTransformPoints)(RwV3d*, RwV3d*, int, RwMatrix*);
inline RwStream* (*_rwStreamInitialize)(RwStream* stream, int rwOwned, RwStreamType type, RwStreamAccessType accessType, const void* pData);