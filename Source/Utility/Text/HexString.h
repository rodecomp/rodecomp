#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_HEXSTRING_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_HEXSTRING_H

#include <cstdint>
#include <span>
#include <string>

int ParseHexString(const char* text);
std::string FormatHexString(std::span<const std::uint8_t> data, bool uppercase);

#endif
