#include "Utility/Text/Base64.h"

#include <algorithm>

namespace {
  // STRING: st_01143
  const char standardAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  // STRING: st_01144
  const char urlAlphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789-_";
  // GLOBAL: gl_24501
  const char* alphabets[] = {standardAlphabet, urlAlphabet};

  // OFFSET: 0x0061AD10
  // FUNCTION: fn_04416
  unsigned Position(unsigned char value) {
    if (value >= 'A' && value <= 'Z')
      return value - 'A';
    else if (value >= 'a' && value <= 'z')
      return value - 'a' + ('Z' - 'A') + 1;
    else if (value >= '0' && value <= '9')
      return value - '0' + ('Z' - 'A') + ('z' - 'a') + 2;
    else if (value == '+' || value == '-')
      return 62;
    else if (value == '/' || value == '_')
      return 63;
    else
      return value;
  }
}

// OFFSET: 0x0061AB10
// FUNCTION: fn_04415
std::string InsertLinebreaks(std::string text, unsigned int distance) {
  if (text.empty()) {
    return "";
  }

  for (unsigned int pos = distance; pos < text.size(); pos += distance + 1) {
    text.insert(pos, "\n", 1);
  }

  return text;
}

// OFFSET: 0x006195C0
// FUNCTION: fn_04411
std::string DecodeBase64(std::string encoded, bool removeLinebreaks) {
  if (encoded.empty())
    return std::string();

  if (removeLinebreaks) {
    std::string copy(encoded);
    copy.erase(std::remove(copy.begin(), copy.end(), '\n'), copy.end());
    return Base64Decode(copy, false);
  }

  size_t length = encoded.length();
  size_t pos = 0;
  size_t approxLength = length / 4 * 3;
  std::string ret;
  ret.reserve(approxLength);

  while (pos < length) {
    size_t posOfChar1 = Position(encoded[pos + 1]);
    ret.push_back(static_cast<std::string::value_type>(((Position(encoded[pos + 0])) << 2) + ((posOfChar1 & 0x30) >> 4)));
    if ((pos + 2 < length) && encoded[pos + 2] != '=' && encoded[pos + 2] != '.') {
      unsigned int posOfChar2 = Position(encoded[pos + 2]);
      ret.push_back(static_cast<std::string::value_type>(((posOfChar1 & 0x0f) << 4) + ((posOfChar2 & 0x3c) >> 2)));
      if ((pos + 3 < length) && encoded[pos + 3] != '=' && encoded[pos + 3] != '.') {
        ret.push_back(static_cast<std::string::value_type>(((posOfChar2 & 0x03) << 6) + Position(encoded[pos + 3])));
      }
    }
    pos += 4;
  }

  return ret;
}

// OFFSET: 0x00619CF0
// FUNCTION: fn_04412
__declspec(noinline) std::string Base64Decode(const std::string& encoded, bool removeLinebreaks) {
  return DecodeBase64(encoded, removeLinebreaks);
}

// INLINED
template <typename String> static std::string Encode(String bytes, bool urlSafe) {
  return EncodeBase64(reinterpret_cast<const unsigned char*>(bytes.data()), static_cast<unsigned int>(bytes.length()), urlSafe);
}

// INLINED
template <typename String, unsigned int lineLength> static std::string EncodeWithLinebreaks(String bytes) {
  return InsertLinebreaks(EncodeBase64(bytes, false), lineLength);
}

// INLINED
template <typename String> static std::string EncodePem(String bytes) {
  return EncodeWithLinebreaks<String, 64>(bytes);
}

// INLINED
template <typename String> static std::string EncodeMime(String bytes) {
  return EncodeWithLinebreaks<String, 76>(bytes);
}

// OFFSET: 0x0061A950
// FUNCTION: fn_51565
std::string EncodeBase64Mime(const std::string& input) {
  return EncodeMime(input);
}

// OFFSET: 0x0061AA30
// FUNCTION: fn_51571
std::string EncodeBase64Pem(const std::string& input) {
  return EncodePem(input);
}

// OFFSET: 0x00619D70
// FUNCTION: fn_04413
std::string EncodeBase64(const std::string& input, bool urlSafe) {
  return Encode(input, urlSafe);
}

// OFFSET: 0x00619E10
// FUNCTION: fn_04414
std::string EncodeBase64(const unsigned char* input, unsigned int length, bool urlSafe) {
  const unsigned int encodedLength = (length + 2) / 3 * 4;
  const unsigned char padding = urlSafe ? '.' : '=';
  const char* alphabet = alphabets[urlSafe];
  std::string encoded;
  encoded.reserve(encodedLength);

  unsigned int index = 0;
  while (index < length) {
    encoded.push_back(alphabet[(input[index + 0] & 0xfc) >> 2]);
    if (index + 1 < length) {
      encoded.push_back(alphabet[((input[index + 0] & 0x03) << 4) + ((input[index + 1] & 0xf0) >> 4)]);
      if (index + 2 < length) {
        encoded.push_back(alphabet[((input[index + 1] & 0x0f) << 2) + ((input[index + 2] & 0xc0) >> 6)]);
        encoded.push_back(alphabet[input[index + 2] & 0x3f]);
      } else {
        encoded.push_back(alphabet[(input[index + 1] & 0x0f) << 2]);
        encoded.push_back(padding);
      }
    } else {
      encoded.push_back(alphabet[(input[index + 0] & 0x03) << 4]);
      encoded.push_back(padding);
      encoded.push_back(padding);
    }
    index += 3;
  }

  return encoded;
}
