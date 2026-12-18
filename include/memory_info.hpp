#pragma once

#include <cstddef>
#include <cstdint>
#include <optional>
#include <string>
#include <string_view>
#include <vector>

enum class FieldStatus
{
    Missing,
    Valid,
    Malformed
};

struct MemoryField
{
    std::optional<std::uint64_t> value;
    FieldStatus status = FieldStatus::Missing;
};

struct MemoryInfo
{
    MemoryField total;
    MemoryField free;
    MemoryField available;

    MemoryField buffers;
    MemoryField cached;

    MemoryField swapTotal;
    MemoryField swapFree;
};

enum class ParseStatus
{
    Complete,
    Partial,
    Failure
};

struct ReadResult
{
    bool success = false;
    std::vector<std::string> lines;
};

ReadResult read_meminfo(const std::string& path);

std::optional<std::uint64_t> extract_value(
    std::string_view line,
    std::size_t colonPosition);

ParseStatus parse_meminfo(
    const std::vector<std::string>& lines,
    MemoryInfo& memory);

std::string format_memory(const MemoryField& field);
