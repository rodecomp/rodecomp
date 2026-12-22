#include "Utility/Text/Tokenizer.h"
#include "Client/Application/ErrorDialog.h"
#include "Render/DeviceContext/DCSurface.h"

#include <cctype>
#include <cwctype>

// OFFSET: 0x00AF5970
// FUNCTION: fn_18248
void CTokenizer::Parse(std::istream& input) {
  char text[1024];
  input.getline(text, sizeof(text));
  this->Parse(std::string(text));
}

// OFFSET: 0x00AF7680
// FUNCTION: fn_18261
void CTokenizer::Parse(const std::string& text) {
  enum class State { Token = 1, Whitespace = 2 };
  char token[1024];
  unsigned int length = 0;
  State state = State::Token;
  const int size = static_cast<int>(text.size());
  this->tokens.erase(this->tokens.begin(), this->tokens.end());

  int index = 0;
  for (; index < size; ++index) {
    switch (state) {
    case State::Token:
      if (text[index] == '/' && text[index + 1] == '/') {
        return;
      }

      if (std::iswspace(static_cast<wchar_t>(text[index])) && text[index] >= 0) {
        if (index != 0) {
          token[length] = '\0';
          this->tokens.push_back(std::string(token));
          length = 0;
        }
        state = State::Whitespace;
      } else {
        token[length++] = text[index];
      }
      break;
    case State::Whitespace:
      if (!std::iswspace(static_cast<wchar_t>(text[index])) || text[index] < 0) {
        --index;
        state = State::Token;
      }
      break;
    }
  }

  if (state != State::Whitespace && index != 0) {
    token[length] = '\0';
    this->tokens.push_back(std::string(token));
  }
}

// OFFSET: 0x00AF6DD0
// FUNCTION: fn_52071
void CTokenizer::LowercaseTokens() {
  for (unsigned int index = 0; index < this->tokens.size(); ++index) {
    std::string& token = this->tokens[index];
    for (unsigned int position = 0; position < token.size(); ++position) {
      if (token[position] > 0) {
        if (std::isupper(token[position]) != 0) {
          token[position] += 32;
        }
      } else {
        ++position;
      }
    }
  }
}

// OFFSET: 0x00AF7170
// FUNCTION: fn_51563
void CTokenizer::UppercaseTokens() {
  for (unsigned int index = 0; index < this->tokens.size(); ++index) {
    std::string& token = this->tokens[index];
    for (unsigned int position = 0; position < token.size(); ++position) {
      if (token[position] > 0) {
        if (std::islower(token[position]) != 0) {
          token[position] -= 32;
        }
      } else {
        ++position;
      }
    }
  }
}
