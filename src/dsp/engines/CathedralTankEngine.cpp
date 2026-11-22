#include "../FaustBridge.h"
#include <mutex>

#if defined(_MSC_VER)
#pragma warning(push)
#pragma warning(disable : 4100 4189 4244 4305 4458)
#endif
#include "CathedralTankDsp.h"
#if defined(_MSC_VER)
#pragma warning(pop)
#endif

namespace vibreit {

std::unique_ptr<IReverbEngine> createCathedralTankEngine() {
    return std::make_unique<FaustEngineWrapper<CathedralTankDsp>>();
}

} // namespace vibreit
