#pragma once

#include "IOutputPath.h"

#include <cstddef>
#include <filesystem>
#include <memory>

class OutputPathFilesystem final : public IOutputPath
{
public:
    explicit OutputPathFilesystem(const std::filesystem::path& path);

    std::unique_ptr<std::ostream> Open(const std::string& fileName) override;

    /**
     * \brief The amount of already closed files that could not be written completely, for example due to a full disk.
     */
    [[nodiscard]] size_t IncompleteFileCount() const;

private:
    std::filesystem::path m_path;
    // Shared with the opened streams since they can outlive this object
    std::shared_ptr<size_t> m_incomplete_file_count;
};
