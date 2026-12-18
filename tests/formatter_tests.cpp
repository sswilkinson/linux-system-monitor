#include "memory_info.hpp"
#include "test_support.hpp"

void test_memory_conversion()
{
    MemoryField field;
    field.status = FieldStatus::Valid;

    field.value = 0;
    CHECK(format_memory(field) == "0.0 MiB");

    field.value = 512;
    CHECK(format_memory(field) == "0.5 MiB");

    field.value = 1024;
    CHECK(format_memory(field) == "1.0 MiB");

    field.value = 1048576;
    CHECK(format_memory(field) == "1.0 GiB");

    field.value = 1572864;
    CHECK(format_memory(field) == "1.5 GiB");
}

void test_invalid_fields()
{
    MemoryField field;

    field.status = FieldStatus::Missing;
    CHECK(format_memory(field) == "N/A");

    field.status = FieldStatus::Malformed;
    CHECK(format_memory(field) == "N/A");
}

void test_inconsistent_field()
{
    MemoryField field;

    // Valid status without a value must still produce N/A.
    field.status = FieldStatus::Valid;
    field.value.reset();

    CHECK(format_memory(field) == "N/A");
}

void test_rounding_boundaries()
{
    MemoryField field;
    field.status = FieldStatus::Valid;

    field.value = 51;
    CHECK(format_memory(field) == "0.0 MiB");

    field.value = 52;
    CHECK(format_memory(field) == "0.1 MiB");

    field.value = 153;
    CHECK(format_memory(field) == "0.1 MiB");

    field.value = 154;
    CHECK(format_memory(field) == "0.2 MiB");
}

void test_gib_boundary()
{
    MemoryField field;
    field.status = FieldStatus::Valid;

    field.value = 1048575;
    CHECK(format_memory(field) == "1024.0 MiB");

    field.value = 1048576;
    CHECK(format_memory(field) == "1.0 GiB");

    field.value = 1048577;
    CHECK(format_memory(field) == "1.0 GiB");
}

void test_invalid_status_with_value()
{
    MemoryField field;

    field.value = 1024;
    field.status = FieldStatus::Malformed;

    CHECK(format_memory(field) == "N/A");

    field.status = FieldStatus::Missing;

    CHECK(format_memory(field) == "N/A");
}

void test_formatting_does_not_modify_field()
{
    MemoryField field;
    field.value = 1572864;
    field.status = FieldStatus::Valid;

    const auto originalValue = field.value;
    const auto originalStatus = field.status;

    format_memory(field);
    format_memory(field);

    CHECK(field.value == originalValue);
    CHECK(field.status == originalStatus);
}

int main()
{
    test_memory_conversion();
    test_invalid_fields();
    test_inconsistent_field();
    test_rounding_boundaries();
    test_gib_boundary();
    test_invalid_status_with_value();
    test_formatting_does_not_modify_field();
}
