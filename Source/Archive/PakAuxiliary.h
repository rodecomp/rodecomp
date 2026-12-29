#ifndef RAGNAROK_SOURCE_ARCHIVE_PAKAUXILIARY_H
#define RAGNAROK_SOURCE_ARCHIVE_PAKAUXILIARY_H

#include <span>

std::int64_t ReadAuxiliaryIdentifier(std::span<const std::uint8_t> data);

#endif
