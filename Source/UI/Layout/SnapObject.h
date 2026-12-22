#ifndef RAGNAROK_SOURCE_UI_LAYOUT_SNAPOBJECT_H
#define RAGNAROK_SOURCE_UI_LAYOUT_SNAPOBJECT_H

#include <list>

class UIWindow;

class SnapObject {
public:
  SnapObject();
  virtual ~SnapObject();
  int AdjacentSide(const SnapObject& other) const;
  bool Overlaps(int start, int otherStart, int end, int otherEnd) const;
  void AddEdge(SnapObject* object, int side);
  void Link(SnapObject* object, int side);
  void Remove(SnapObject* object);
  bool Contains(SnapObject* target);
  bool ContainsUpward(SnapObject* target);
  __forceinline bool ContainsAbove(SnapObject* target);
  bool Connected(SnapObject* target);
  int GetHeight() const;
  void AccumulateHeight(int& height, int side) const;
  void MoveBranch(int dx, int dy, int side);
  void MoveEdge(int dx, int dy, int side);

  /* 0004 */ UIWindow* window;
  /* 0008 */ std::list<SnapObject*> edges[4];
  /* 0028 */ int visited;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(sizeof(SnapObject) == 44);
#endif

#endif
