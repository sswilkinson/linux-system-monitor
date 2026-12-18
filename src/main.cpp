#include "memory_info.hpp"

#include <iomanip>
#include <iostream>


void print_field(const std::string& name, const MemoryField& field)
{
    std::cout << "  " << std::left << std::setw(16) << name
              << std::right << std::setw(12)
              << format_memory(field) << '\n';
}

void print_memory_info(const MemoryInfo& memory)
{
    std::cout << "\nPhysical Memory\n";
    std::cout << "------------------------------\n";

    print_field("Total:", memory.total);
    print_field("Free:", memory.free);
    print_field("Available:", memory.available);
    print_field("Buffers:", memory.buffers);
    print_field("Cached:", memory.cached);

    std::cout << "\nSwap Memory\n";
    std::cout << "------------------------------\n";

    print_field("Total:", memory.swapTotal);
    print_field("Free:", memory.swapFree);
}

// --------------------------------------------------
// Main
// --------------------------------------------------

int main()
{
    // std::cout << std::unitbuf;  // Shameful CLion-specific line to show print messages while debugging. Keep it commented out on the repo

    std::cout << "Linux System Monitor starting...\n";

    const ReadResult result = read_meminfo("/proc/meminfo");

    if (result.success)
        std::cout << "File reading: Success\n";
    else
        std::cout << "File reading: Failed\n";

    MemoryInfo memory;

    const ParseStatus parseStatus = parse_meminfo(result.lines, memory);

    switch (parseStatus)
    {
        case ParseStatus::Complete:
            std::cout << "Parsing: Complete\n";
            break;

        case ParseStatus::Partial:
            std::cout << "Parsing: Partial success\n";
            break;

        case ParseStatus::Failure:
            std::cout << "Parsing: Failed\n";
            break;
    }

    print_memory_info(memory);
    std::cout << '\n';

    return result.success ? 0 : 1;
}
