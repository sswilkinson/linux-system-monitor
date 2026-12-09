#include "memory_info.hpp"

#include <charconv>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <system_error>

// --------------------------------------------------
// File reading
// --------------------------------------------------

ReadResult read_meminfo(const std::string& path)
{
    ReadResult result;

    std::ifstream file(path);

    if (!file.is_open())
        return result;

    std::string line;

    while (std::getline(file, line))
        result.lines.push_back(line);

    result.success = file.eof() && !file.bad();

    return result;
}

// --------------------------------------------------
// Numeric parsing
// --------------------------------------------------

std::optional<std::uint64_t> extract_value(
    std::string_view line,
    std::size_t colonPosition)
{
    std::string_view value = line.substr(colonPosition + 1);

    // Skip leading whitespace.
    const auto first = value.find_first_not_of(" \t");

    if (first == std::string_view::npos)
        return std::nullopt;

    value.remove_prefix(first);

    std::uint64_t number = 0;

    const char* begin = value.data();
    const char* end = begin + value.size();

    const auto [ptr, error] = std::from_chars(begin, end, number);

    if (error != std::errc{} || ptr == begin)
        return std::nullopt;

    // Require whitespace between the number and unit.
    if (ptr == end || (*ptr != ' ' && *ptr != '\t'))
        return std::nullopt;

    // Skip whitespace.
    const char* unit = ptr;

    while (unit != end && (*unit == ' ' || *unit == '\t'))
        ++unit;

    // Require the expected kB unit.
    if (end - unit < 2 || unit[0] != 'k' || unit[1] != 'B')
        return std::nullopt;

    unit += 2;

    // Reject unexpected trailing characters.
    while (unit != end && (*unit == ' ' || *unit == '\t'))
        ++unit;

    if (unit != end)
        return std::nullopt;

    return number;
}

// --------------------------------------------------
// Field parsing
// --------------------------------------------------

void update_field(
    MemoryField& field,
    bool& seen,
    const std::string& line,
    std::size_t colonPosition)
{
    // Duplicate fields are always considered malformed.
    if (seen)
    {
        field.value.reset();
        field.status = FieldStatus::Malformed;
        return;
    }

    seen = true;

    if (colonPosition == std::string::npos)
    {
        field.status = FieldStatus::Malformed;
        return;
    }

    auto value = extract_value(line, colonPosition);

    if (!value)
    {
        field.status = FieldStatus::Malformed;
        return;
    }

    field.value = *value;
    field.status = FieldStatus::Valid;
}

// --------------------------------------------------
// Memory information parser
// --------------------------------------------------

ParseStatus parse_meminfo(
    const std::vector<std::string>& lines,
    MemoryInfo& memory)
{
    bool totalSeen = false;
    bool freeSeen = false;
    bool availableSeen = false;
    bool buffersSeen = false;
    bool cachedSeen = false;
    bool swapTotalSeen = false;
    bool swapFreeSeen = false;

    for (const auto& line : lines)
    {
        const auto delimiter = line.find_first_of(": \t");

        const std::string_view name =
            delimiter == std::string::npos
                ? std::string_view(line)
                : std::string_view(line.data(), delimiter);

        const auto colonPosition = line.find(':');

        if (name == "MemTotal")
            update_field(memory.total, totalSeen, line, colonPosition);
        else if (name == "MemFree")
            update_field(memory.free, freeSeen, line, colonPosition);
        else if (name == "MemAvailable")
            update_field(memory.available, availableSeen, line, colonPosition);
        else if (name == "Buffers")
            update_field(memory.buffers, buffersSeen, line, colonPosition);
        else if (name == "Cached")
            update_field(memory.cached, cachedSeen, line, colonPosition);
        else if (name == "SwapTotal")
            update_field(memory.swapTotal, swapTotalSeen, line, colonPosition);
        else if (name == "SwapFree")
            update_field(memory.swapFree, swapFreeSeen, line, colonPosition);
    }

    const MemoryField* fields[] =
    {
        &memory.total,
        &memory.free,
        &memory.available,
        &memory.buffers,
        &memory.cached,
        &memory.swapTotal,
        &memory.swapFree
    };

    std::size_t validCount = 0;

    for (const auto* field : fields)
    {
        if (field->status == FieldStatus::Valid)
            ++validCount;
    }

    if (validCount == 7)
        return ParseStatus::Complete;

    if (validCount == 0)
        return ParseStatus::Failure;

    return ParseStatus::Partial;
}

// --------------------------------------------------
// Presentation
// --------------------------------------------------

std::string format_memory(const MemoryField& field)
{
    if (field.status != FieldStatus::Valid || !field.value)
        return "N/A";

    constexpr double KB_PER_MB = 1024.0;
    constexpr double KB_PER_GB = 1024.0 * 1024.0;

    const double value = static_cast<double>(*field.value);

    std::ostringstream output;

    output << std::fixed << std::setprecision(1);

    if (value >= KB_PER_GB)
        output << value / KB_PER_GB << " GiB";
    else
        output << value / KB_PER_MB << " MiB";

    return output.str();
}
