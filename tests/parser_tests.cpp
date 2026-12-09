#include "memory_info.hpp"
#include "test_support.hpp"

#include <limits>
#include <string>
#include <vector>

void test_complete_input()
{
    const std::vector<std::string> lines = {
        "MemTotal: 16384000 kB",
        "MemFree: 4096000 kB",
        "MemAvailable: 8192000 kB",
        "Buffers: 100000 kB",
        "Cached: 2000000 kB",
        "SwapTotal: 4096000 kB",
        "SwapFree: 2048000 kB"
    };

    MemoryInfo memory;

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Complete);
    CHECK(memory.total.value == 16384000);
    CHECK(memory.free.value == 4096000);
    CHECK(memory.available.status == FieldStatus::Valid);
}

void test_missing_field()
{
    const std::vector<std::string> lines = {
        "MemTotal: 16384000 kB",
        "MemFree: 4096000 kB"
    };

    MemoryInfo memory;

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Partial);
    CHECK(memory.total.status == FieldStatus::Valid);
    CHECK(memory.available.status == FieldStatus::Missing);
}

void test_malformed_field()
{
    const std::vector<std::string> lines = {
        "MemTotal: 16384000 kB",
        "MemFree: invalid kB",
        "MemAvailable: 8192000 kB",
        "Buffers: 100000 kB",
        "Cached: 2000000 kB",
        "SwapTotal: 4096000 kB",
        "SwapFree: 2048000 kB"
    };

    MemoryInfo memory;

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Partial);
    CHECK(memory.free.status == FieldStatus::Malformed);
    CHECK(!memory.free.value);
    CHECK(memory.total.status == FieldStatus::Valid);
    CHECK(memory.available.status == FieldStatus::Valid);
}

void test_zero_value()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "MemTotal: 0 kB"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Partial);
    CHECK(memory.total.status == FieldStatus::Valid);
    CHECK(memory.total.value.has_value());
    CHECK(*memory.total.value == 0);
}

void test_duplicate_field_only()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "MemTotal: 16384000 kB",
        "MemTotal: 8192000 kB"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Failure);
    CHECK(memory.total.status == FieldStatus::Malformed);
    CHECK(!memory.total.value);
}

void test_duplicate_field_with_valid_fields()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "MemTotal: 16384000 kB",
        "MemTotal: 8192000 kB",
        "MemFree: 4096000 kB",
        "MemAvailable: 8192000 kB"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Partial);
    CHECK(memory.total.status == FieldStatus::Malformed);
    CHECK(!memory.total.value);
    CHECK(memory.free.status == FieldStatus::Valid);
    CHECK(memory.available.status == FieldStatus::Valid);
}

void test_unknown_fields()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "UnknownField: 12345 kB",
        "HugePages_Total: 10"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Failure);
}

void test_overflow()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "MemTotal: 18446744073709551616 kB"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Failure);
    CHECK(memory.total.status == FieldStatus::Malformed);
}

void test_missing_unit()
{
    MemoryInfo memory;

    const std::vector<std::string> lines = {
        "MemTotal: 16384000"
    };

    CHECK(parse_meminfo(lines, memory) == ParseStatus::Failure);
    CHECK(memory.total.status == FieldStatus::Malformed);
}

void test_empty_input()
{
    MemoryInfo memory;

    CHECK(parse_meminfo({}, memory) == ParseStatus::Failure);
    CHECK(memory.total.status == FieldStatus::Missing);
}

int main()
{
    test_complete_input();
    test_missing_field();
    test_malformed_field();
    test_zero_value();
    test_duplicate_field_only();
    test_duplicate_field_with_valid_fields();
    test_unknown_fields();
    test_overflow();
    test_missing_unit();
    test_empty_input();
}
