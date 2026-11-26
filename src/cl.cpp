#include "cl.hpp"

#define GL_MAX_COMPUTE_WORK_GROUP_COUNT 0x91BE

using namespace geode::prelude;

const isize MIN_MAX_COMPUTE_WORK_GROUP_COUNT = 65535;

static bool gpuCoreCountFetched = false;
static bool fetchFailed = false;
static isize gpuCoreCount = -1;

bool fetchGPUCoreCount() {
    GLint maxComputeWorkGroupCountX = 0;
    glGetIntegeri_v(GL_MAX_COMPUTE_WORK_GROUP_COUNT, 0, &maxComputeWorkGroupCountX);
    gpuCoreCount = static_cast<isize>(maxComputeWorkGroupCountX);
    return true;
}

isize getGPUCoreCount() {
    if (!gpuCoreCountFetched)
        fetchFailed = !fetchGPUCoreCount();
    if (fetchFailed)
        gpuCoreCount = MIN_MAX_COMPUTE_WORK_GROUP_COUNT;

    int setting = Mod::get()->getSettingValue<int>("gpu_core_count");     
    if (setting != 0 && setting < gpuCoreCount)
        return setting;
    
    return gpuCoreCount;
}

$on_mod(Loaded) {
    getGPUCoreCount();
}