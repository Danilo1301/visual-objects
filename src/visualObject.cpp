#include "visualObject.h"

#include "aml-psdk/renderware/RpAtomic.h"
#include "main.h"
#include "mod/logger.h"

#include "loaddff.h"

#include <cstring>
#include <unistd.h>
#include <cerrno>
#include <cstring>

#include "aml-psdk/game_sa/plugin.h"
#include "aml-psdk/game_sa/entity/Ped.h"
#include "aml-psdk/renderware/RpClump.h"
#include "aml-psdk/game_sa/engine/ModelInfo.h"

#include "mod/logger.h"

#include <cstring>

static void AddAtomicPiece(
    VisualObject* visual,
    RpAtomic* sourceAtomic
)
{
    if(visual == nullptr || sourceAtomic == nullptr)
        return;

    RpAtomic* atomic = RpAtomicClone(sourceAtomic);

    if(atomic == nullptr)
    {
        logger->Error("CreateVisualObject: RpAtomicClone failed");
        return;
    }

    RwFrame* frame = RwFrameCreate();

    if(frame == nullptr)
    {
        logger->Error("CreateVisualObject: RwFrameCreate failed");

        RpAtomicDestroy(atomic);
        return;
    }

    RpAtomicSetFrame(atomic, frame);
    atomic->renderCallBack = AtomicDefaultRenderCallBack;

    RwFrameUpdateObjects(frame);

    VisualObjectPiece piece;

    piece.atomic = atomic;
    piece.frame = frame;
    piece.isVisible = true;

    visual->pieces.push_back(piece);
}

static void CollectClumpAtomics(
    RpClump* clump,
    VisualObject* visual
)
{
    if(clump == nullptr || visual == nullptr)
        return;

    RpClumpForAllAtomics(
        clump,
        [](RpAtomic* atomic, void* data)
        {
            VisualObject* visual = (VisualObject*)data;

            if(atomic == nullptr)
                return atomic;

            RwFrame* frame =
                (RwFrame*)atomic->object.object.parent;

            logger->Info(
                "VisualObject: ATOMIC=%p geometry=%p frame=%p",
                atomic,
                atomic->geometry,
                frame
            );

            if(frame)
            {
                logger->Info(
                    "VisualObject: frame child=%p next=%p root=%p",
                    frame->child,
                    frame->next,
                    frame->root
                );

                logger->Info(
                    "VisualObject: frame pos=(%.2f %.2f %.2f)",
                    frame->modelling.pos.x,
                    frame->modelling.pos.y,
                    frame->modelling.pos.z
                );
            }

            AddAtomicPiece(
                visual,
                atomic
            );

            return atomic;
        },
        visual
    );

    logger->Info(
        "VisualObject: TOTAL ATOMICS=%d",
        (int)visual->pieces.size()
    );
}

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
)
{
    if(entity == nullptr)
    {
        logger->Error(
            "CreateVisualObject: entity is null"
        );

        return nullptr;
    }

    if(modelId < 0)
    {
        logger->Error(
            "CreateVisualObject: invalid modelId=%d",
            modelId
        );

        return nullptr;
    }

    CBaseModelInfo* modelInfo = CModelInfo::ms_modelInfoPtrs[modelId];

    if(modelInfo == nullptr)
    {
        logger->Error(
            "CreateVisualObject: modelInfo is null modelId=%d",
            modelId
        );

        return nullptr;
    }

    if(modelInfo->m_pRwObject == nullptr)
    {
        logger->Error(
            "CreateVisualObject: model is not loaded modelId=%d",
            modelId
        );

        return nullptr;
    }

    VisualObject* visual =
        new VisualObject(
            modelId,
            entity,
            boneId,
            x,
            y,
            z,
            rx,
            ry,
            rz
        );

    RwObject* rwObject = modelInfo->m_pRwObject;

    logger->Info(
        "VisualObject: rwObject=%p",
        rwObject
    );

    if(rwObject == nullptr)
    {
        logger->Info("VisualObject: rwObject NULL");
    }

    logger->Info(
        "VisualObject: type=%d rpATOMIC=%d rpCLUMP=%d",
        rwObject->type,
        rpATOMIC,
        rpCLUMP
    );

    if(rwObject->type == rpCLUMP)
    {
        logger->Info("VisualObject: -> CLUMP");

        RpClump* clump = (RpClump*)rwObject;

        CollectClumpAtomics(
            clump,
            visual
        );
    }
    else if(rwObject->type == rpATOMIC)
    {
        logger->Info("VisualObject: -> ATOMIC");

        AddAtomicPiece(
            visual,
            (RpAtomic*)rwObject
        );
    }
    else
    {
        logger->Info(
            "VisualObject: -> UNKNOWN TYPE %d",
            rwObject->type
        );
    }

    if(visual->pieces.empty())
    {
        logger->Error(
            "CreateVisualObject: no atomics found modelId=%d",
            modelId
        );

        delete visual;

        return nullptr;
    }

    g_VisualObjects.push_back(visual);

    logger->Info(
        "CreateVisualObject: modelId=%d pieces=%d entity=%p",
        modelId,
        (int)visual->pieces.size(),
        entity
    );

    return visual;
}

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
)
{
    if(entity == nullptr)
    {
        logger->Error(
            "CreateVisualObject: entity is null"
        );

        return nullptr;
    }

    if(dffPath == nullptr || dffPath[0] == '\0')
    {
        logger->Error(
            "CreateVisualObject: dffPath is invalid"
        );

        return nullptr;
    }

    VisualObject* visual =
        new VisualObject(
            -1,
            entity,
            boneId,
            x,
            y,
            z,
            rx,
            ry,
            rz
        );

    RpAtomic* atomic = nullptr;
    RwFrame* frame = nullptr;

    logger->Info(
        "CreateVisualObject: loading DFF path=%s",
        dffPath
    );

    if(!LoadDFF(
        dffPath,
        false,
        &atomic,
        &frame
    ))
    {
        logger->Error(
            "CreateVisualObject: LoadDFF failed"
        );

        delete visual;
        return nullptr;
    }

    VisualObjectPiece piece;

    piece.atomic = atomic;
    piece.frame = frame;
    piece.isVisible = true;

    visual->pieces.push_back(piece);

    g_VisualObjects.push_back(visual);

    logger->Info(
        "CreateVisualObject: DFF loaded atomic=%p frame=%p entity=%p",
        atomic,
        frame,
        entity
    );

    return visual;
}

static bool GetEntityMatrix(
    CEntity* entity,
    RwMatrix* matrix
)
{
    if(entity == nullptr || matrix == nullptr)
        return false;

    CMatrix* entityMatrix =
        entity->m_matrix;

    if(entityMatrix == nullptr)
        return false;

    CVector right =
        entityMatrix->GetRight();

    CVector up =
        entityMatrix->GetUp();

    CVector forward =
        entityMatrix->GetForward();

    CVector position =
        entity->GetPosition();

    matrix->right.x = right.x;
    matrix->right.y = right.y;
    matrix->right.z = right.z;

    matrix->up.x = up.x;
    matrix->up.y = up.y;
    matrix->up.z = up.z;

    matrix->at.x = forward.x;
    matrix->at.y = forward.y;
    matrix->at.z = forward.z;

    matrix->pos.x = position.x;
    matrix->pos.y = position.y;
    matrix->pos.z = position.z;

    return true;
}

static bool UpdatePedBoneFrame(
    VisualObject* visual,
    VisualObjectPiece& piece
)
{
    CPed* ped =
        (CPed*)visual->entity;

    if(ped == nullptr ||
       ped->m_pRwClump == nullptr)
        return false;

    RpHAnimHierarchy* hierarchy =
        GetAnimHierarchyFromSkinClump(
            ped->m_pRwClump
        );

    if(hierarchy == nullptr)
        return false;

    int boneIndex =
        RpHAnimIDGetIndex(
            hierarchy,
            visual->boneId
        );

    if(boneIndex < 0)
        return false;

    RwMatrix* boneMatrix =
        &hierarchy->pMatrixArray[boneIndex];

    memcpy(
        &piece.frame->modelling,
        boneMatrix,
        sizeof(RwMatrix)
    );

    RwV3d position =
    {
        visual->offset.x,
        visual->offset.y,
        visual->offset.z
    };

    RwV3dTransformPoints(
        &position,
        &position,
        1,
        boneMatrix
    );

    piece.frame->modelling.pos =
        position;

    return true;
}

static bool UpdateEntityFrame(
    VisualObject* visual,
    VisualObjectPiece& piece
)
{
    RwMatrix* matrix =
        &piece.frame->modelling;

    if(!GetEntityMatrix(
        visual->entity,
        matrix
    ))
    {
        return false;
    }

    RwV3d position =
    {
        visual->offset.x,
        visual->offset.y,
        visual->offset.z
    };

    RwV3dTransformPoints(
        &position,
        &position,
        1,
        matrix
    );

    matrix->pos =
        position;

    return true;
}

static bool UpdateVisualObjectPiece(
    VisualObject* visual,
    VisualObjectPiece& piece
)
{
    if(visual == nullptr ||
       visual->entity == nullptr ||
       piece.atomic == nullptr ||
       piece.frame == nullptr)
    {
        return false;
    }

    if(visual->boneId >= 0)
    {
        CPed* ped =
            static_cast<CPed*>(
                visual->entity
            );

        if(ped == nullptr)
            return false;

        if(!UpdatePedBoneFrame(
            visual,
            piece
        ))
        {
            return false;
        }
    }
    else
    {
        if(!UpdateEntityFrame(
            visual,
            piece
        ))
        {
            return false;
        }
    }

    if(
        visual->rotation.x != 0.0f ||
        visual->rotation.y != 0.0f ||
        visual->rotation.z != 0.0f
    )
    {
        CVector rotX(
            1.0f,
            0.0f,
            0.0f
        );

        RwFrameRotate(
            piece.frame,
            &rotX,
            visual->rotation.x,
            rwCOMBINEPRECONCAT
        );

        CVector rotY(
            0.0f,
            1.0f,
            0.0f
        );

        RwFrameRotate(
            piece.frame,
            &rotY,
            visual->rotation.y,
            rwCOMBINEPRECONCAT
        );

        CVector rotZ(
            0.0f,
            0.0f,
            1.0f
        );

        RwFrameRotate(
            piece.frame,
            &rotZ,
            visual->rotation.z,
            rwCOMBINEPRECONCAT
        );
    }

    if(
        visual->scale.x != 1.0f ||
        visual->scale.y != 1.0f ||
        visual->scale.z != 1.0f
    )
    {
        CVector scale(
            visual->scale.x,
            visual->scale.y,
            visual->scale.z
        );

        RwFrameScale(
            piece.frame,
            &scale,
            rwCOMBINEPRECONCAT
        );
    }

    RwFrameUpdateObjects(
        piece.frame
    );

    return true;
}

void RenderVisualObjects(CEntity* entity)
{
    if(entity == nullptr)
        return;

    for(VisualObject* visual : g_VisualObjects)
    {
        if(visual == nullptr)
            continue;

        if(visual->entity != entity)
            continue;

        if(!visual->isVisible)
            continue;

        for(VisualObjectPiece& piece :
            visual->pieces)
        {
            if(!piece.isVisible)
                continue;

            if(!UpdateVisualObjectPiece(
                visual,
                piece
            ))
            {
                continue;
            }

            if(piece.atomic != nullptr)
            {
                piece.atomic->renderCallBack(
                    piece.atomic
                );
            }
        }
    }
}

void DestroyVisualObject(
    VisualObject* visual
)
{
    if(visual == nullptr)
        return;

    for(auto it = g_VisualObjects.begin();
        it != g_VisualObjects.end();
        ++it)
    {
        if(*it == visual)
        {
            g_VisualObjects.erase(it);
            break;
        }
    }

    for(VisualObjectPiece& piece :
        visual->pieces)
    {
        if(piece.atomic != nullptr)
        {
            RpAtomicDestroy(
                piece.atomic
            );

            piece.atomic = nullptr;
        }

        if(piece.frame != nullptr)
        {
            RwFrameDestroy(
                piece.frame
            );

            piece.frame = nullptr;
        }
    }

    delete visual;
}