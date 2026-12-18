
#include "memory_info.hpp"
#include "test_support.hpp"

int main()
{
    const ReadResult result = read_meminfo("/proc/meminfo");

    CHECK(result.success);
    CHECK(!result.lines.empty());

    MemoryInfo memory;

    const ParseStatus status = parse_meminfo(result.lines, memory);

    CHECK(status == ParseStatus::Complete);

    CHECK(memory.total.status == FieldStatus::Valid);
    CHECK(memory.free.status == FieldStatus::Valid);
    CHECK(memory.available.status == FieldStatus::Valid);
    CHECK(memory.buffers.status == FieldStatus::Valid);
    CHECK(memory.cached.status == FieldStatus::Valid);
    CHECK(memory.swapTotal.status == FieldStatus::Valid);
    CHECK(memory.swapFree.status == FieldStatus::Valid);
}
