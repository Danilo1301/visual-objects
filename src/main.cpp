#include "main.h"

#include <cstddef>
#include <fstream>
#include <functional>
#include <mutex>
#include <queue>
#include <sys/stat.h>
#include <unistd.h>
#include <vector>

#include "aml-psdk/game_sa/Events.h"
#include "aml-psdk/game_sa/engine/FileMgr.h"
#include "aml-psdk/game_sa/entity/Ped.h"
#include "aml-psdk/game_sa/other/Pools.h"
#include "aml-psdk/game_sa/utils/OpcodeCaller_test.h"
#include "aml-psdk/gta_base/RGBA.h"
#include "aml-psdk/gta_base/Vector.h"
#include "aml-psdk/renderware/RpAtomic.h"
#include "aml-psdk/renderware/RpClump.h"
#include "aml-psdk/renderware/RwStream.h"

#include "config.h"
#include "mod/logger.h"

#include "menuSZK/imenuSZK.h"

#include "visualObject.h"

IMenuSZK* menuSZK = nullptr;

MYMODCFG(com.daniloszk.visualobjects_szk, Test SZK, 1.0, DaniloSZK);

static std::mutex g_CommandsMutex;
static std::queue<std::function<void()>> g_CommandsQueue;

void RunOnCommandsThread(std::function<void()> fn)
{
    std::lock_guard<std::mutex> lock(g_CommandsMutex);

    g_CommandsQueue.push(std::move(fn));
}

void ProcessCommands()
{
    std::queue<std::function<void()>> commands;

    {
        std::lock_guard<std::mutex> lock(g_CommandsMutex);

        commands.swap(g_CommandsQueue);
    }

    while (!commands.empty())
    {
        commands.front()();
        commands.pop();
    }
}

VisualObject* AddObjectToPed(CPed* ped, std::string dffName, int boneId)
{
    std::string dffPath = GetModFolder() + "/models/" + dffName;

    auto visual = CreateVisualObject(ped, dffPath.c_str(), boneId, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f);

    if (visual == nullptr) { logger->Error("Test: failed to create VisualObject ", dffName.c_str()); }

    return visual;
}

void CreateEditMenu()
{
    static float rotX = 0.0f;
    static float rotY = 0.0f;
    static float rotZ = 0.0f;

    const float step = 10.0f;

    auto onValueChange = []()
    {
        for (auto visual : g_VisualObjects)
        {
            if (visual == nullptr) continue;

            visual->rotation = CVector(rotX, rotY, rotZ);
        }
    };

    logger->Info("part 1");

    auto window = menuSZK->CreateWindow(400, 400, 800, "Configuracao", "");

    logger->Info("part 2");

    {
        auto item = window->AddFloatOptions("X", &rotX, -360.0f, 360.0f, step);
        item->onValueChange->Add(onValueChange);
    }

    {
        auto item = window->AddFloatOptions("Y", &rotY, -360.0f, 360.0f, step);
        item->onValueChange->Add(onValueChange);
    }

    {
        auto item = window->AddFloatOptions("Z", &rotZ, -360.0f, 360.0f, step);
        item->onValueChange->Add(onValueChange);
    }

    logger->Info("part end");
}

void Test()
{
    logger->Info("Test: started");

    int playerActor = -1;

    bool playerResult = Command<Commands::GET_PLAYER_CHAR>(0, &playerActor);

    logger->Info("GET_PLAYER_CHAR result=%d actor=%d", (int)playerResult, playerActor);

    if (playerActor == -1)
    {
        logger->Error("Test: invalid player actor");

        return;
    }

    CPed* player = CPools::GetPed(playerActor);

    if (player == nullptr)
    {
        logger->Error("Test: CPools::GetPed returned null");

        return;
    }

    logger->Info("Test: player=%p rwClump=%p", player, player->m_pRwClump);

    //

    int modelId = 1300;

    Command<Commands::REQUEST_MODEL>(modelId);
    Command<Commands::LOAD_ALL_MODELS_NOW>();

    if (!Command<Commands::HAS_MODEL_LOADED>(modelId))
    {

        logger->Info("model nao carregado");
        return;
    }
    else
    {
        logger->Info("DIZ QUE FOI CARREGADO");
    }

    for (int i = 0; i < CPools::ms_pPedPool->m_nSize; i++)
    {
        CPed* ped = CPools::ms_pPedPool->GetAt(i);

        if (!ped) continue;

        auto bag = AddObjectToPed(ped, "bag1.dff", 4);
        bag->rotation = CVector(90, 90, 0);

        auto cap = AddObjectToPed(ped, "helmet1.dff", 8);
        cap->rotation = CVector(90, 0, 0);
    }

    logger->Info("Test: finished");

    CreateEditMenu();
}

void TestRwStream()
{
    const char* path = "/storage/emulated/0/Android_unprotected/data/"
                       "com.rockstargames.gtasa/files/test.dff";

    logger->Info("TestRwStream: path=%s", path);

    if (access(path, F_OK) != 0)
    {
        logger->Error("TestRwStream: access failed errno=%d error=%s", errno, strerror(errno));

        return;
    }

    logger->Info("TestRwStream: file exists");

    RwStream* stream = RwStreamOpen((RwStreamType)2, (RwStreamAccessType)1, path);

    logger->Info("TestRwStream: stream=%p", stream);

    if (stream == nullptr)
    {
        logger->Error("TestRwStream: RwStreamOpen failed");
        return;
    }

    logger->Info("TestRwStream: RwStreamOpen SUCCESS");

    RwStreamClose(stream, 0);
}

ON_MOD_PRELOAD()
{
    logger->SetTag("VisualObjects-PSDK");

    logger->Info("Mod preloaded");
}

ON_MOD_LOAD()
{
    logger->Info("Mod loaded");

    menuSZK = (IMenuSZK*)GetInterface("menuSZK_v2");

    if (menuSZK == nullptr)
    {
        logger->Error("MenuSZK interface was not found. Do you have it installed?");

        return;
    }

    menuSZK->AddCellphoneScript("~b~Criar Visual Object", "", []() { RunOnCommandsThread(Test); });

    menuSZK->AddCellphoneScript("~b~Test RW Stream", "", []() { RunOnCommandsThread([]() { TestRwStream(); }); });

    //

    pGTASA = aml->GetLib("libGTASA.so");
    hGTASA = aml->GetLibHandle("libGTASA.so");

    SET_TO(GetFirstAtomic, aml->GetSym(hGTASA, "_Z14GetFirstAtomicP7RpClump"));
    SET_TO(GetAnimHierarchyFromSkinClump, aml->GetSym(hGTASA, "_Z29GetAnimHierarchyFromSkinClumpP7RpClump"));
    SET_TO(RpHAnimIDGetIndex, aml->GetSym(hGTASA, "_Z17RpHAnimIDGetIndexP16RpHAnimHierarchyi"));
    SET_TO(RwV3dTransformPoints, aml->GetSym(hGTASA, "_Z20RwV3dTransformPointsP5RwV3dPKS_iPK11RwMatrixTag"));
    SET_TO(_rwStreamInitialize,
        aml->GetSym(hGTASA,
            "_Z19_"
            "rwStreamInitializeP8RwStreami12RwStreamType18RwSt"
            "reamAccessTypePKv"));

    //

    Events::gameProcessEvent += []() { ProcessCommands(); };

    Events::pedRenderEvent.after += [](CPed* ped) { RenderVisualObjects(ped); };

    logger->Info("Menu script registered");
}