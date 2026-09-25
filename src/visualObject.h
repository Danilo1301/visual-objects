#pragma once

#include "main.h"

#include <vector>

struct CEntity;

enum eRenderType : int
{
    ATOMIC_RENDERER = 0,
    CLUMP_RENDERER = 1
};

struct VisualObjectPiece
{
    RpAtomic* atomic = nullptr;
    RwFrame* frame = nullptr;
    bool isVisible = true;
};

class VisualObject
{
public:
    int modelId;

    CEntity* entity;

    int boneId;

    CVector offset;
    CVector rotation;
    CVector scale;

    bool isVisible;

    std::vector<VisualObjectPiece> pieces;

    VisualObject(
        int modelId,
        CEntity* entity,
        int boneId,
        float x,
        float y,
        float z,
        float rx,
        float ry,
        float rz
    )
    {
        this->modelId = modelId;
        this->entity = entity;
        this->boneId = boneId;

        offset.x = x;
        offset.y = y;
        offset.z = z;

        rotation.x = rx;
        rotation.y = ry;
        rotation.z = rz;

        scale.x = 1.0f;
        scale.y = 1.0f;
        scale.z = 1.0f;

        isVisible = true;
    }

    void SetVisible(bool visible)
    {
        isVisible = visible;
    }

    void SetPieceVisible(int index, bool visible)
    {
        if(index < 0 || index >= (int)pieces.size())
            return;

        pieces[index].isVisible = visible;
    }

    void ShowOnlyPiece(int index)
    {
        for(int i = 0; i < (int)pieces.size(); ++i)
            pieces[i].isVisible = i == index;
    }

    void ShowAllPieces()
    {
        for(VisualObjectPiece& piece : pieces)
            piece.isVisible = true;
    }

    void HideAllPieces()
    {
        for(VisualObjectPiece& piece : pieces)
            piece.isVisible = false;
    }

    int GetPieceCount() const
    {
        return (int)pieces.size();
    }
};

inline std::vector<VisualObject*> g_VisualObjects;

VisualObject* CreateVisualObject(
    CEntity* entity,
    int modelId,
    int boneId,
    float x,
    float y,
    float z,
    float rx,
    float ry,
    float rz
);

VisualObject* CreateVisualObject(
    CEntity* entity,
    const char* dffPath,
    int boneId,
    float x,
    float y,
    float z,
    float rx,
    float ry,
    float rz
);

void RenderVisualObjects(CEntity* entity);

void DestroyVisualObject(VisualObject* visual);