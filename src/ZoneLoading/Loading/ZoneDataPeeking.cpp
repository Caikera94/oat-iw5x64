#include "ZoneDataPeeking.h"

#include <algorithm>

ZoneDataPeeking::ZoneDataPeeking(std::istream& stream)
    : m_stream(stream)
{
}

void ZoneDataPeeking::EnsureHasEnoughData(const size_t size)
{
    const auto currentSize = m_data.size();
    if (size > currentSize)
    {
        m_data.resize(size);
        m_stream.read(&m_data[currentSize], size - currentSize);

        // Peeking past the end of a small file must not leave the stream unusable: zero the
        // part that could not be read and clear the fail state so the caller can still seek.
        const auto readCount = static_cast<size_t>(m_stream.gcount());
        if (readCount < size - currentSize)
        {
            std::fill(m_data.begin() + static_cast<std::ptrdiff_t>(currentSize + readCount), m_data.end(), static_cast<char>(0));
            m_stream.clear();
        }
    }
}
