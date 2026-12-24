#ifndef PLANETED_APLMODULE_H
#define PLANETED_APLMODULE_H

namespace Planeted
{
    class PDSL_Runtime;

    class APLModule
    {
    public:
        APLModule(PDSL_Runtime &runtime);

        void PushScope();
        void PopScope();
    protected:
        PDSL_Runtime &runtime;
    };
}
#endif // PLANETED_IPLMODULE_H
