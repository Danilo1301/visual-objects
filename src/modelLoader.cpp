#include "modelLoader.h"

#include "mod/logger.h"

/*

const modelId = 1224
0247: load_model modelId 
038B: load_requested_models 
6009: 0@ = create_visual_object_to_char_bone $PLAYER_ACTOR model_id modelId bone 3 offset Rifle4_X Rifle4_Y Rifle4_Z rotation 180.0 156.0 2.0 
0249: release_model modelId 

*/

struct ModelLoadRequest
{
    int modelId;
    std::function<void()> callback;
    bool loading = false;
};

std::vector<ModelLoadRequest> _requests;

void ModelLoader::LoadModel(int modelId, std::function<void()> callback)
{
    logger->Info("Loading model %d...", modelId);

    logger->Info("Added to queue");

    _requests.push_back({
        modelId,
        callback
    });
}

void ModelLoader::Process()
{
    for(auto it = _requests.begin(); it != _requests.end();)
    {
        logger->Info("part 1");

        if(!it->loading)
        {
            it->loading = true;

            // Command<Commands::REQUEST_MODEL>(it->modelId);
            // Command<Commands::LOAD_ALL_MODELS_NOW>();
        }
        
        bool loaded = false;

        logger->Info("part do player");

        // if(Command<Commands::IS_PLAYER_PLAYING>(0))
        // {
        //     logger->Info("caling HAS_MODEL_LOADED %d", it->modelId);

        //     loaded = Command<Commands::HAS_MODEL_LOADED>(it->modelId);

        //     //logger->Info("v = %d", (int)v);
        //     logger->Info("loaded = %d", (int)loaded);
        // }

        logger->Info("cabo player");

        if(loaded)
        {
            auto callback = it->callback;

            logger->Info("%d finished loading", it->modelId);

            it = _requests.erase(it);

            callback();
        }
        else
        {
            ++it;
        }

        logger->Info("part 2 called ok");
    }
}