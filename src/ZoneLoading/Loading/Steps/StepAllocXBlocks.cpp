#include "StepAllocXBlocks.h"

#include "Loading/Exception/InvalidXBlockSizeException.h"
#include "Loading/Exception/UnexpectedEndOfFileException.h"

namespace
{
    constexpr uint64_t MAX_XBLOCK_SIZE = 0x3C000000; // ~1GB

    class StepAllocXBlocks final : public ILoadingStep
    {
    public:
        void PerformStep(ZoneLoader& zoneLoader, ILoadingStream& stream) override
        {
            const auto blockCount = static_cast<unsigned>(zoneLoader.m_blocks.size());

            std::vector<xblock_size_t> blockSizes(blockCount);
            const auto blockSizesLength = sizeof(xblock_size_t) * blockCount;
            if (stream.Load(blockSizes.data(), blockSizesLength) != blockSizesLength)
                throw UnexpectedEndOfFileException();

            uint64_t totalMemory = 0;
            for (unsigned int block = 0; block < blockCount; block++)
            {
                totalMemory += blockSizes[block];
            }

            if (totalMemory > MAX_XBLOCK_SIZE)
            {
                throw InvalidXBlockSizeException(totalMemory, MAX_XBLOCK_SIZE);
            }

            for (unsigned int block = 0; block < blockCount; block++)
            {
                zoneLoader.m_blocks[block]->Alloc(blockSizes[block]);
            }
        }
    };
} // namespace

namespace step
{
    std::unique_ptr<ILoadingStep> CreateStepAllocXBlocks()
    {
        return std::make_unique<StepAllocXBlocks>();
    }
} // namespace step
