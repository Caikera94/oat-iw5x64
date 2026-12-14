#pragma once
#include "Writing/IWritingStep.h"

#include <cstdint>

class StepWriteByte final : public IWritingStep
{
    uint8_t m_value;

public:
    explicit StepWriteByte(uint8_t value);

    void PerformStep(ZoneWriter* zoneWriter, IWritingStream* stream) override;
};
