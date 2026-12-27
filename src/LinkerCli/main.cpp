#include "Linker.h"
#include "Utils/Logging/Log.h"

#include <exception>

int main(const int argc, const char** argv)
{
    con::init();

    LinkerArgs args;
    auto shouldContinue = true;
    if (!args.ParseArgs(argc, argv, shouldContinue))
        return 1;

    if (!shouldContinue)
        return 0;

    try
    {
        const auto linker = Linker::Create(std::move(args));

        return linker->Start() ? 0 : 1;
    }
    catch (const std::exception& e)
    {
        con::error("Linker failed: {}", e.what());
        return 1;
    }
}
