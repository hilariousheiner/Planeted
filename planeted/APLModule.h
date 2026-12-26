#ifndef PLANETED_APLMODULE_H
#define PLANETED_APLMODULE_H

namespace Planeted
{
    class PDSL_Runtime;

    class APLModule
    {
    public:
        APLModule(PDSL_Runtime &runtime);
        virtual ~APLModule() = default;

        virtual void PushScope();
        virtual void PopScope();
    protected:
        PDSL_Runtime &runtime;
    };
}
#endif // PLANETED_IPLMODULE_H
