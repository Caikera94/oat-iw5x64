#pragma once

#include "Writing/IZoneWriterFactory.h"

#include <memory>

namespace IW5X64
{
    class ZoneWriterFactory final : public IZoneWriterFactory
    {
    public:
        [[nodiscard]] std::unique_ptr<ZoneWriter> CreateWriter(const Zone& zone) const override;
    };
} // namespace IW5X64
