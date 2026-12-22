#ifndef RAGNAROK_SOURCE_UI_LAYOUT_SNAPMGR_H
#define RAGNAROK_SOURCE_UI_LAYOUT_SNAPMGR_H

#include <list>

class SnapObject;
class UIWindow;

class CSnapMgr {
public:
  CSnapMgr();
  virtual ~CSnapMgr();
  void SetRoot(UIWindow* window);
  void Add(UIWindow* window);
  void Remove(UIWindow* window);
  void Clear();
  bool IsRoot(const SnapObject* object) const;
  bool IsRoot(const UIWindow* window) const;
  bool Contains(const UIWindow* window) const;
  bool Connected(UIWindow* from, UIWindow* to);
  bool ConnectedToRoot(UIWindow* window);
  void UpdateLinks(SnapObject* object);
  void Refresh(UIWindow* window);
  void CaptureOrigins(UIWindow* window);
  void ConstrainGroup(UIWindow* window, int& dx, int& dy);
  __forceinline bool RootContainsAbove(SnapObject* target);
  void MoveConnected(UIWindow* window, int dx, int dy);
  void MoveEdge(UIWindow* window, int dx, int dy, int side);
  void MoveGroup(UIWindow* window, int dx, int dy);
  bool AtTop(SnapObject* object);
  bool AtBottom(SnapObject* object, int dy);

  /* 0004 */ SnapObject* root;
  /* 0008 */ std::list<SnapObject*> objects;

private:
  void ResetVisited();
  SnapObject* Find(const UIWindow* window) const;
  CSnapMgr(const CSnapMgr&) = delete;
  CSnapMgr& operator=(const CSnapMgr&) = delete;
};

extern int g_snapOppositeSide[4];
extern bool g_snapEnabled;
extern int g_snapDirection;
extern CSnapMgr g_snapMgr;

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(CSnapMgr) == 16);
#endif

#endif
