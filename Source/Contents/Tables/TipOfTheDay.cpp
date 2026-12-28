#include "Contents/Tables/TipOfTheDay.h"
#include "Contents/Tables/TipBoxTitles.h"
#include "Client/Input/InputCharset.h"
#include "Contents/Configuration/ServiceConfiguration.h"
#include "Contents/Configuration/ServiceEnums.h"
#include "File/File.h"
#include "File/ResourcePath.h"
#include "UI/Window/UIWindowMgr.h"
#include "UI/Text/TextWrapping.h"

#include "Network/TextEncoding.h"

#include <cctype>
#include <cstdio>
#include <cstring>
#include <windows.h>

// GLOBAL: gl_24741
CTipOfTheDay g_tipOfTheDay;

// OFFSET: 0x00AE7760
// FUNCTION: fn_18079
int CTipOfTheDay::Load() {
  this->m_bTryLoading = true;
  char* fileBuf = nullptr;
  int fileSize = 0;

  const char* fName;
  bool bDataFolder = false;

  if (g_serviceType == ServiceKorea) {
    fName = "tipOfTheday.txt";
  } else if (g_serviceType == ServiceUae) {
    fName = g_windowMgr.tipOfTheDayEnglish ? "tipoftheday.txt" : "tipOfTheday_Eng.txt";
  } else {
    fName = g_serverLanguage->ServiceName("tipofday.txt");

    if (!ResourceExists(fName, 0)) {
      goto fail;
    }

    bDataFolder = true;
  }

  if (bDataFolder) {
    CFile fp;

    if (!fp.Open(fName, 0, true, false)) {
      goto fail;
    }

    fileSize = static_cast<int>(fp.GetSize());
    fileBuf = new char[fileSize + 1];
    fp.Read(fileBuf, fileSize);
    fp.Close();
  } else {
    FILE* file = std::fopen(fName, "r");

    if (file == nullptr) {
      goto fail;
    }

    std::fseek(file, 0, SEEK_END);
    fileSize = std::ftell(file);
    fileBuf = new char[fileSize + 1];
    std::fseek(file, 0, SEEK_SET);
    std::fread(fileBuf, fileSize, 1, file);
    std::fclose(file);
  }

  goto parse;

fail:
  return 0;

parse:
  fileBuf[fileSize] = 0;

  char* baseBuf = fileBuf;
  StringList tmpList;

  for (int i = 0; i < fileSize; ++i) {
    switch (fileBuf[i]) {
    case '#':
      fileBuf[i] = 0;
      AppendLine(tmpList, baseBuf);
      this->m_tipList.push_back(tmpList);
      tmpList.clear();
      baseBuf = fileBuf + i + 1;
      break;
    case '\n':
      fileBuf[i] = 0;
      AppendLine(tmpList, baseBuf);
      baseBuf = fileBuf + i + 1;
      break;
    }
  }

  if (fileBuf) {
    delete[] fileBuf;
  }

  return 1;
}

// OFFSET: 0x00AE7710
// FUNCTION: fn_18078
StringList& CTipOfTheDay::GetTip(int index) {
  if (this->m_bTryLoading == false) {
    this->Load();
  }

  if (static_cast<unsigned>(index) >= this->m_tipList.size() || index < 0) {
    return this->m_tipList[0];
  }

  return this->m_tipList[index];
}

// OFFSET: 0x009B45D0
// FUNCTION: fn_13832
void SplitTitle(const char* text, std::vector<std::string>& lines, int width) {
  const char* current = text;
  const char* end = current + std::char_traits<char>::length(current);
  const char* limit = current + width;
  const char* begin = current;

  while (current < end) {
    if (current >= limit || *current == '\n') {
      {
        const std::string line(begin, current);
        lines.push_back(line);
      }
      begin = current;
      limit = current + width;
    }

    current = g_serverLanguage->NextChar(current, 0);
  }
}

// OFFSET: 0x00AE7060
// FUNCTION: fn_18065
char* Lowercase(char* text) {
  for (char* current = text; current < text + std::strlen(text); current = CharNextExA(static_cast<unsigned short>(g_textCodePage), current, 0)) {
    if (*current > 0 && std::isupper(*current)) {
      *current += 32;
    }
  }

  return text;
}
