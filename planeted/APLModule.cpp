#include "APLModule.h"

#include "PDSL.h"

namespace Planeted
{
    APLModule::APLModule(PDSL_Runtime &runtime)
        : runtime(runtime)
    { }

    void APLModule::PushScope() {}
    void APLModule::PopScope() {}
}
