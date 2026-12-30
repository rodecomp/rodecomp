#ifndef RAGNAROK_SOURCE_CONTENTS_CAMERA_CAMERA_H
#define RAGNAROK_SOURCE_CONTENTS_CAMERA_CAMERA_H

#include "Contents/Camera/CameraFrame.h"
#include "Contents/Camera/CameraState.h"
#include "Contents/World/WorldModelView.h"

class CWorld;
class CSkyBox;

enum CameraShakeDuration : unsigned {
  CAMERA_SHAKE_DEFAULT = 0,
  CAMERA_SHAKE_SHORT = 1,
};

extern float g_cameraDistance;
extern float g_cameraMinDistance;
extern float g_cameraBaseDistance;
extern float g_projectionScale;
extern float g_cameraPitch;
extern float g_indoorCameraPitch;
extern float g_indoorCameraDistance;
extern float g_outdoorCameraPitch;
extern float g_outdoorCameraDistance;

// VTABLE: vt_01610
class CView {
public:
  CView();
  virtual ~CView();
  virtual void Reset();
  virtual void OnExitFrame();
  virtual void Render();
  virtual void Update();

  matrix ViewMatrixForYaw(float yaw) const;
  void Forward(float* output) const;
  void UpdateViewMatrix();

  void ApplyShake();
  void StartShake(int enabled, unsigned duration, float horizontal, float distance, float pitch);
  void SetAmplitudes(float horizontal, float distance, float pitch);
  void AddDistance(float delta);
  void AddPitch(float delta);
  void AddYaw(float delta);
  void Smooth();
  void SetUp(const vector3d& up);

  /* 0004 */ CameraShake shake;
  /* 0020 */ CameraState camera;
  /* 0050 */ vector3d backupCurrentTarget{0.0f, 0.0f, 0.0f};
  /* 005C */ unsigned char backupCurrentAnglesAndDistance[0xC];
  /* 0068 */ vector3d backupDesiredTarget{0.0f, 0.0f, 0.0f};
  /* 0074 */ unsigned char backupDesiredAnglesAndDistance[0xC];
  /* 0080 */ CameraFrame frame;
  /* 00F8 */ WorldViewSpatial spatial;
  /* 01B0 */ CWorld* scene;
  /* 01B4 */ CSkyBox* skyBox;
};

#if defined(_WIN32) && !defined(_WIN64)
static_assert(offsetof(CView, camera) == 0x0020);
static_assert(offsetof(CView, frame) == 0x0080);
static_assert(offsetof(CView, spatial) == 0x00F8);
static_assert(offsetof(CView, scene) == 0x01B0);
static_assert(sizeof(CView) == 0x1B8);
#endif

#endif
