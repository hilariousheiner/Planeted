#ifndef PLANETED_MESHMODULE_H
#define PLANETED_MESHMODULE_H

#include "APLModule.h"
#include "PLTypeInfo.h"

namespace Planeted
{
    class PDSL_Runtime;

    class MeshModule : public APLModule
    {
    public:
        MeshModule(PDSL_Runtime &runtime);

        PLTypeInfo *GetMeshTypeInfo() const;

    private:
        PLTypeInfo *meshTypeInfo;
    };
}
#endif
