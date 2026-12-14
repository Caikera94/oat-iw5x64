#pragma once

#include "Game/IW5X64/IW5X64.h"
#include "Menu/IMenuWriter.h"

#include <memory>
#include <string>

namespace menu
{
    class IWriterIW5X64 : public IWriter
    {
    public:
        virtual void WriteFunctionDef(const std::string& functionName, const IW5X64::Statement_s* statement) = 0;
        virtual void WriteMenu(const IW5X64::menuDef_t& menu) = 0;
    };

    std::unique_ptr<IWriterIW5X64> CreateMenuWriterIW5X64(std::ostream& stream);
} // namespace menu
