#pragma once

#include <functional>

class ModelLoader {
public:
    static void LoadModel(int modelId, std::function<void()> callback);
    static void Process();
};