#pragma once

#include "mod/iaml.h"

#include <string>
#include <sys/stat.h>

inline void CreateDirectoryIfNeeded(const std::string& path)
{
    mkdir(path.c_str(), 0777);
}

inline std::string GetModFolder()
{
    std::string dataRootPath =
        aml->GetAndroidDataRootPath();

    std::string folderName =
        "visualObjects";

    std::string modFolder =
        dataRootPath +
        "/mods/data/" +
        folderName;

    CreateDirectoryIfNeeded(
        dataRootPath + "/mods"
    );

    CreateDirectoryIfNeeded(
        dataRootPath + "/mods/data"
    );

    CreateDirectoryIfNeeded(
        modFolder
    );

    CreateDirectoryIfNeeded(
        modFolder + "/assets"
    );

    return modFolder + "/";
}

inline std::string GetModAssetPath(
    const std::string& relativePath)
{
    return GetModFolder() +
           "assets/" +
           relativePath;
}