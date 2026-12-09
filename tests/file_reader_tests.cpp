
#include "memory_info.hpp"
#include "test_support.hpp"

#include <filesystem>
#include <fstream>

int main()
{
    namespace fs = std::filesystem;

    const fs::path directory =
        fs::temp_directory_path() / "linux-system-monitor-tests";

    fs::remove_all(directory);
    fs::create_directories(directory);

    const fs::path validFile = directory / "valid.txt";
    const fs::path emptyFile = directory / "empty.txt";
    const fs::path missingFile = directory / "missing.txt";

    // Valid file.
    {
        std::ofstream file(validFile);
        file << "MemTotal: 16384000 kB\n";
        file << "MemFree: 4096000 kB\n";
    }

    const ReadResult valid = read_meminfo(validFile.string());

    CHECK(valid.success);
    CHECK(valid.lines.size() == 2);

    // Empty file.
    {
        std::ofstream file(emptyFile);
    }

    const ReadResult empty = read_meminfo(emptyFile.string());

    CHECK(empty.success);
    CHECK(empty.lines.empty());

    // Nonexistent file.
    const ReadResult missing = read_meminfo(missingFile.string());

    CHECK(!missing.success);
    CHECK(missing.lines.empty());

    // Actual system integration test.
    const ReadResult system = read_meminfo("/proc/meminfo");

    CHECK(system.success);
    CHECK(!system.lines.empty());

    fs::remove_all(directory);
}
