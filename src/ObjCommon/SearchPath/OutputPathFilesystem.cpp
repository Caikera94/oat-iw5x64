#include "OutputPathFilesystem.h"

#include "Utils/Logging/Log.h"

#include <format>
#include <fstream>
#include <iostream>

namespace fs = std::filesystem;

namespace
{
    // Reports data that could not be written, which std::ofstream would silently drop on destruction
    class CheckedFileStream final : public std::ofstream
    {
    public:
        CheckedFileStream(std::ofstream stream, std::string fileName, std::shared_ptr<size_t> incompleteFileCount)
            : std::ofstream(std::move(stream)),
              m_file_name(std::move(fileName)),
              m_incomplete_file_count(std::move(incompleteFileCount))
        {
        }

        ~CheckedFileStream() override
        {
            const auto writeFailed = bad();
            clear();
            close();

            if (writeFailed || fail())
            {
                con::error("Failed to write all data to file '{}', the disk may be full", m_file_name);
                ++*m_incomplete_file_count;
            }
        }

        CheckedFileStream(const CheckedFileStream& other) = delete;
        CheckedFileStream(CheckedFileStream&& other) noexcept = delete;
        CheckedFileStream& operator=(const CheckedFileStream& other) = delete;
        CheckedFileStream& operator=(CheckedFileStream&& other) noexcept = delete;

    private:
        std::string m_file_name;
        std::shared_ptr<size_t> m_incomplete_file_count;
    };
} // namespace

OutputPathFilesystem::OutputPathFilesystem(const fs::path& path)
    : m_path(fs::weakly_canonical(path)),
      m_incomplete_file_count(std::make_shared<size_t>(0uz))
{
}

std::unique_ptr<std::ostream> OutputPathFilesystem::Open(const std::string& fileName)
{
    const auto fullNewPath = fs::weakly_canonical(m_path / fileName);

    if (!fullNewPath.string().starts_with(m_path.string()))
        return nullptr;

    const auto containingDirectory = fullNewPath.parent_path();

    std::error_code ec;
    fs::create_directories(containingDirectory, ec);
    if (ec)
    {
        con::error("Failed to create folder '{}' when try to open file '{}'", containingDirectory.string(), fileName);
        return nullptr;
    }

    if (fs::is_directory(fullNewPath, ec))
    {
        con::warn("Not writing '{}': a directory of that name already exists in the output, so the asset cannot be stored beside it",
                  fileName);
        return nullptr;
    }

    std::ofstream stream(fullNewPath, std::ios::binary | std::ios::out);
    if (!stream.is_open())
    {
        con::error("Failed to open file '{}'", fileName);
        return nullptr;
    }

    return std::make_unique<CheckedFileStream>(std::move(stream), fileName, m_incomplete_file_count);
}

size_t OutputPathFilesystem::IncompleteFileCount() const
{
    return *m_incomplete_file_count;
}
