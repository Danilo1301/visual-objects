$NDKPath = Get-Content $PSScriptRoot/NDKPath.txt

Write-Output "NDK located at: $NDKPath"

$buildScript = "$NDKPath/build/ndk-build"

if (-not ($PSVersionTable.PSEdition -eq "Core"))
{
    $buildScript += ".cmd"
}

Write-Output "[BUILD] Starting NDK..."

& $buildScript NDK_PROJECT_PATH=$PSScriptRoot APP_BUILD_SCRIPT=$PSScriptRoot/Android.mk NDK_APPLICATION_MK=$PSScriptRoot/Application.mk NDK_DEBUG=0 -j4

if ($LASTEXITCODE -ne 0)
{
    Write-Output "[BUILD] Failed!"
    Exit $LASTEXITCODE
}

Write-Output "[BUILD] Done!"

$soFile = "$PSScriptRoot/libs/arm64-v8a/libVisualObjectsSZK_64.so"
$androidPath = "/storage/emulated/0/Android_unprotected/data/com.rockstargames.gtasa/mods/"

Write-Output "[ADB] Copying .so..."

& adb push $soFile $androidPath

if ($LASTEXITCODE -ne 0)
{
    Write-Output "[ADB] Failed!"
    Exit $LASTEXITCODE
}

Write-Output "[ADB] Done!"

Exit 0