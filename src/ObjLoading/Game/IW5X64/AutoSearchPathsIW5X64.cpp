#include "AutoSearchPathsIW5X64.h"

const std::vector<std::string>& AutoSearchPathsIW5X64::RecognizedZoneDirs() const
{
    static std::vector<std::string> recognizedZoneDirs = {
        "zone/english",
        "zone/french",
        "zone/german",
        "zone/italian",
        "zone/spanish",
        "zone/british",
        "zone/russian",
        "zone/polish",
        "zone/korean",
        "zone/taiwanese",
        "zone/japanese",
        "zone/chinese",
        "zone/thai",
        "zone/leet",
        "zone/czech",
        "zone/dlc",
    };
    return recognizedZoneDirs;
}

const std::vector<std::string>& AutoSearchPathsIW5X64::AdditionalSearchPaths() const
{
    static std::vector<std::string> additionalSearchPaths = {
        "main",
    };
    return additionalSearchPaths;
}
