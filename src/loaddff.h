#pragma once

#include "aml-psdk/game_sa/plugin.h"
#include "aml-psdk/renderware/RpAtomic.h"
#include "aml-psdk/renderware/RpClump.h"
#include "aml-psdk/renderware/RwStream.h"
#include "mod/logger.h"

#include <fstream>
#include <vector>

#include "main.h"

struct RpAtomic;
struct RwFrame;

inline bool LoadDFF(const char* name, bool doPrelit, RpAtomic** atomic, RwFrame** frame)
{
    logger->Info("LoadDFF: START");

    if(!name || !atomic || !frame)
        return false;

    *atomic = nullptr;
    *frame = nullptr;

    logger->Info("LoadDFF: path=%s", name);

    std::ifstream file(name, std::ios::binary | std::ios::ate);

    if(!file.is_open())
    {
        logger->Info("LoadDFF: failed to open file");
        return false;
    }

    std::streamsize fileSize = file.tellg();

    if(fileSize <= 0)
    {
        logger->Info("LoadDFF: invalid file size=%lld", (long long)fileSize);
        return false;
    }

    file.seekg(0, std::ios::beg);

    std::vector<uint8_t> buffer((size_t)fileSize);

    if(!file.read(
        reinterpret_cast<char*>(buffer.data()),
        fileSize
    ))
    {
        logger->Info("LoadDFF: failed to read file");
        return false;
    }

    file.close();

    logger->Info(
        "LoadDFF: file loaded size=%lld",
        (long long)fileSize
    );

    if(fileSize >= 4)
    {
        logger->Info(
            "LoadDFF: header=%02X %02X %02X %02X",
            buffer[0],
            buffer[1],
            buffer[2],
            buffer[3]
        );
    }

    struct RwStreamMemoryData
    {
        void* memBlock;
        size_t size;
    };

    RwStreamMemoryData data;

    data.memBlock = buffer.data();
    data.size = buffer.size();

    logger->Info(
        "LoadDFF: memory=%p size=%zu",
        data.memBlock,
        data.size
    );

   RwStream stream;

    RwStream* initializedStream = _rwStreamInitialize(
        &stream,
        false,
        rwSTREAMMEMORY,
        rwSTREAMREAD,
        &data
    );

    logger->Info(
        "LoadDFF: _rwStreamInitialize=%p",
        initializedStream
    );

    if(!initializedStream)
        return false;

    if(!RwStreamFindChunk(
        &stream,
        0x10,
        nullptr,
        nullptr
    ))
    {
        logger->Info("LoadDFF: CLUMP chunk not found");

        RwStreamClose(&stream, &data);
        return false;
    }

    logger->Info("LoadDFF: CLUMP found");

    RpClump* clump = RpClumpStreamRead(&stream);

    logger->Info(
        "LoadDFF: clump=%p",
        clump
    );

    RwStreamClose(&stream, &data);

    if(!clump)
        return false;

    RpAtomic* firstAtomic = GetFirstAtomic(clump);

    logger->Info(
        "LoadDFF: firstAtomic=%p",
        firstAtomic
    );

    if(!firstAtomic)
    {
        RpClumpDestroy(clump);
        return false;
    }

    RpAtomic* clonedAtomic = RpAtomicClone(firstAtomic);

    logger->Info(
        "LoadDFF: clonedAtomic=%p",
        clonedAtomic
    );

    if(!clonedAtomic)
    {
        RpClumpDestroy(clump);
        return false;
    }

    RwFrame* modelFrame = RwFrameCreate();

    logger->Info(
        "LoadDFF: frame=%p",
        modelFrame
    );

    if(!modelFrame)
    {
        RpAtomicDestroy(clonedAtomic);
        RpClumpDestroy(clump);
        return false;
    }

    RpClumpDestroy(clump);

    RpAtomicSetFrame(clonedAtomic, modelFrame);

    clonedAtomic->renderCallBack =
        AtomicDefaultRenderCallBack;

    *atomic = clonedAtomic;
    *frame = modelFrame;

    logger->Info(
        "LoadDFF: SUCCESS atomic=%p frame=%p",
        *atomic,
        *frame
    );

    return true;
}
