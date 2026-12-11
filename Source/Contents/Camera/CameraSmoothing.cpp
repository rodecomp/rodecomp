#include "Contents/Camera/Camera.h"
#include "UI/GameSettings/TalkType.h"
#include "Contents/Camera/CameraState.h"
#include "Contents/Configuration/ServiceOptions.h"
#include "Render/Projection/RendererViewport.h"
#include "Render/Renderer.h"
#include "Render/Drawing/SpriteGeometry.h"
#include "Utility/Math/AffineMatrix.h"
#include "Utility/Math/ScalarConversion.h"

// OFFSET: 0x00ADB070
// FUNCTION: fn_17916
void CView::AddDistance(float delta) {
  this->camera.desiredDistance = delta + this->camera.desiredDistance;
}

// OFFSET: 0x00ADB090
// FUNCTION: fn_17917
void CView::AddPitch(float delta) {
  this->camera.desiredPitch = delta + this->camera.desiredPitch;
}

// OFFSET: 0x00ADB0B0
// FUNCTION: fn_17918
void CView::AddYaw(float delta) {
  this->camera.desiredYaw = delta + this->camera.desiredYaw;
}

// OFFSET: 0x00ADBCD0
// FUNCTION: fn_17926
void CView::Smooth() {
  while (this->camera.desiredYaw >= 360.0f) {
    this->camera.desiredYaw = this->camera.desiredYaw - 360.0f;
  }

  while (this->camera.desiredYaw < 0.0f) {
    this->camera.desiredYaw = this->camera.desiredYaw + 360.0f;
  }

  float difference = this->camera.desiredYaw - this->camera.yaw;

  while (difference >= 180.0f) {
    difference = difference - 360.0f;
  }

  while (-180.0f > difference) {
    difference = difference + 360.0f;
  }

  this->camera.yaw = difference / 10.0f + this->camera.yaw;

  while (this->camera.yaw >= 360.0f) {
    this->camera.yaw = this->camera.yaw - 360.0f;
  }

  while (this->camera.yaw < 0.0f) {
    this->camera.yaw = this->camera.yaw + 360.0f;
  }

  difference = this->camera.desiredPitch - this->camera.pitch;
  difference /= 10.0f;
  this->camera.pitch += difference;
  difference = this->camera.desiredDistance - this->camera.distance;
  difference /= 10.0f;
  this->camera.distance += difference;
  const bool immediate = g_serviceOptions.Get(TT_FIXED_CAMERA_ON_OFF) != 0;
  float x = this->camera.desiredTarget.x;
  float y = this->camera.desiredTarget.y;
  float z = this->camera.desiredTarget.z;
  if (!immediate) {
    x = (x - this->camera.target.x) / 10.0f + this->camera.target.x;
    y = (y - this->camera.target.y) / 10.0f + this->camera.target.y;
    z = (z - this->camera.target.z) / 10.0f + this->camera.target.z;
  }
  this->camera.target.z = z;
  this->camera.target.y = y;
  this->camera.target.x = x;

  float tangent = ClientSine(static_cast<int>(-this->camera.pitch)) / ClientCosine(static_cast<int>(-this->camera.pitch));
  float cotangent = ClientCosine(static_cast<int>(-this->camera.pitch)) / ClientSine(static_cast<int>(-this->camera.pitch));
  g_tangent = tangent * g_projectionScale / g_renderer->UiScaleY();
  g_cotangent = cotangent * g_projectionScale / g_renderer->UiScaleY();

  g_cameraScaleY = 0.000009f * (ClientSine(static_cast<int>(-this->camera.pitch)) / ClientSine(45)) * (g_cameraBaseDistance / this->camera.distance);
  g_cameraScaleX = (g_cameraBaseDistance / this->camera.distance) * 0.000036f;
}
