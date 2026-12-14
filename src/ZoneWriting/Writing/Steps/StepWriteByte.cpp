#include "StepWriteByte.h"

StepWriteByte::StepWriteByte(const uint8_t value)
    : m_value(value)
{
}

void StepWriteByte::PerformStep([[maybe_unused]] ZoneWriter* zoneWriter, IWritingStream* stream)
{
    stream->Write(&m_value, sizeof(m_value));
}
