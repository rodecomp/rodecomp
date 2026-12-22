#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_GROUPEDINTEGER_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_GROUPEDINTEGER_H

#include <cstdint>
#include <string>

char* FormatGroupedInteger(int value, char* output, int capacity);
char* FormatGroupedInteger(std::int64_t value, char* output, int capacity);

int ParseGroupedInteger(const char* text);
std::string FormatByteSize(std::uint64_t bytes, unsigned int precision);

const char* ReverseFindChar(const char* text, char target);

#endif
