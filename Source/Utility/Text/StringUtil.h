#ifndef RAGNAROK_SOURCE_UTILITY_TEXT_STRINGUTIL_H
#define RAGNAROK_SOURCE_UTILITY_TEXT_STRINGUTIL_H

#include <string>
#include <string_view>
#include <vector>
#include <windows.h>

unsigned int CountCharacters(WORD codePage, const char* text, const char* end);
unsigned int CountUtf8Characters(const char* text, const char* end);
unsigned int GetWholeCharacterLength(WORD codePage, const char* text, const char* end);
const char* NextUtf8Character(const char* text);
const char* PreviousUtf8Character(const char* begin, const char* text);
bool ContainsText(const std::string& text, std::string_view pattern);
std::string GetFileNameWithoutExtension(const std::string& path);
std::string GetDirectoryName(const std::string& path);
std::string GetExtension(const std::string& path);
std::string GetFileName(const std::string& path);
bool IsNullOrEmpty(const char* text);
bool IsValidUtf8(std::string_view text);
int RemoveAll(std::string& text, std::string_view pattern);
int ReplaceAll(std::string& text, std::string_view pattern, std::string_view replacement);
std::string FormatDecimal(double value, int precision, bool trimZeros);
std::vector<std::string> Split(std::string_view text, std::string_view delimiter);
void RemoveExtension(std::string& path);
void RemoveFileName(std::string& path);
void ToLower(std::string& text);
std::string ToLowerCopy(std::string text);
void ToUpper(std::string& text);
std::string ToUpperCopy(std::string text);
void Trim(std::string& text, std::string_view characters);
std::string TrimCopy(std::string_view text, std::string_view characters);
void TrimRight(std::string& text, std::string_view characters);
std::string TrimRightCopy(std::string_view text, std::string_view characters);
void TrimLeft(std::string& text, std::string_view characters);
std::string TrimLeftCopy(std::string_view text, std::string_view characters);
std::string Truncate(std::string text, std::size_t length, std::string_view suffix);

#endif
