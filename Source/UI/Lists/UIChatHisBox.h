#ifndef RAGNAROK_SOURCE_UI_LISTS_UICHATHISBOX_H
#define RAGNAROK_SOURCE_UI_LISTS_UICHATHISBOX_H

#include "UI/Lists/UIListBox.h"

#include <cstdint>
#include <list>
#include <string>
#include <vector>

struct ITEM_INFO;
class UIItemTagButton;
class UINaviLinkButton;

class UIChatHisBox : public UIListBox {
public:
  UIChatHisBox();
  ~UIChatHisBox() override;
  bool IsTransmitMouseInput() override;
  void Resize(int width, int height) override;
  void Show(int visible) override;
  void Paint() override;
  void OnCreate(int width, int height) override;
  void OnLBtnDown(int x, int y) override;
  void OnLBtnDblClk(int x, int y) override;
  void OnLBtnUp(int x, int y) override;
  int SendMsg(UIWindow* sender, int message, std::intptr_t argument1, std::intptr_t argument2, std::intptr_t argument3, std::intptr_t argument4) override;
  void Configure(int x, int y, int width, int height, unsigned char transparent) override;
  void Clear() override;
  virtual void AddText(const char* text, std::uint32_t color, const char* style);
  void AddTextWrapped(const char* text, std::uint32_t color, const char* style);
  void AddItemLinkLine(const char* text, std::uint32_t& color, int mode);
  void AddNavigationLinkLine(const char* text, std::uint32_t& color, int mode);
  std::string RenderItemLinks(const char* lineText, std::string& source);
  std::string RenderNavigationLinks(const char* text, std::string& source);
  void RewrapLinkLines(std::vector<std::string>& wrapped, int mode);
  void JoinSplitLinkLines(std::vector<std::string>& lines);
  __declspec(noinline) const char* HistoryText(unsigned int index);
  int SaveChatLog(const char* path);
  int PlainTextLength(std::string text);
  __declspec(noinline) void PlaceNaviLinks(int line);
  void DropOldestLines();
  void ShiftNaviLinks();
  void ClearNaviLinks();
  void DropOldestRecords();
  void AddLinkRecord(const char* name, std::uint32_t value, const char* detail);
  virtual void ResetContents();
  void ShiftItemTags();
  __declspec(noinline) void PlaceItemTags(int line);
  void CopyHistory(const UIChatHisBox& other);
  void Resize(int width, int height, bool flag);
  void RebuildHistory();
  std::string ResolvePlayerTags(const char* name);
  bool Name(const std::string& encoded, std::string& output);
  bool Next(std::string& remaining, std::string& encoded, unsigned& position, const char* original);
  std::string Convert(const std::string& text);
  const std::string BracketName(const std::string& name);
  int Number(std::string text);
  int DecodeCards(std::vector<std::int32_t>& fields, const char* text, int& position, const char& delimiter, const int& length, int field);
  void DecodeOptions(std::vector<int>& options, const char* text, int& position, const int& length, const char& separator,
                     const char& recordSeparator);
  void DecodeItemLinkFields(const std::string& text, std::vector<std::int32_t>& fields);
  bool ItemFromLinkFields(const std::vector<std::int32_t>& fields, ITEM_INFO& item);

  /* 00D4 */ std::list<std::vector<UIItemTagButton*>> itemTags;

  /* 00DC */ std::list<std::vector<UINaviLinkButton*>> naviLinks;
  /* 00E4 */ std::vector<std::uint32_t> lineColors;
  /* 00F0 */ int maxLines;
  /* 00F4 */ std::vector<std::string> history;
  /* 0100 */ std::vector<std::string> historyTexts;
  /* 010C */ std::vector<std::uint32_t> historyColors;
  /* 0118 */ std::vector<std::string> historyItemIds;
};

#endif
