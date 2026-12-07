#include "Client/Session/Session.h"
#include "Contents/Actors/GroundScope.h"
#include "Contents/Camera/Camera.h"
#include "Contents/Effects/Core/EffectLists.h"
#include "Contents/Ground/GroundGeometry.h"
#include "Contents/Ground/GroundRendering.h"
#include "Contents/Models/ModelActor.h"
#include "Contents/Navigation/NavigationManager.h"
#include "Contents/Sound/SoundMaker.h"
#include "Contents/World/World.h"
#include "Contents/World/WorldModelView.h"
#include "Contents/World/WorldSpatialTree.h"
#include "Render/Renderer.h"
#include "Utility/Math/AffineMatrix.h"

#include <cmath>

// GLOBAL: gl_24780
int g_groundOverlayA;

// GLOBAL: gl_24781
int g_groundOverlayB;

// GLOBAL: gl_24782
int g_groundOverlaySkip;

// GLOBAL: gl_24783
int g_groundOverlayC;

namespace {
  // INLINED
  float Absolute(float value) {
    return std::fabs(value);
  }

  // INLINED
  void IncludeRectangle(const int* rectangle, int* output) {
    if (output[0] > rectangle[0]) {
      output[0] = rectangle[0];
    }

    if (output[2] < rectangle[2]) {
      output[2] = rectangle[2];
    }

    if (output[1] > rectangle[1]) {
      output[1] = rectangle[1];
    }

    if (output[3] < rectangle[3]) {
      output[3] = rectangle[3];
    }
  }
}

// OFFSET: 0x00ADB7F0
// FUNCTION: fn_17922
int WorldViewSpatial::ClassifyOriented(const OrientedBounds& bounds) const {
  const ModelViewPlanes& view = this->planes;
  bool clipped = false;

  for (int plane = 0; plane < 6; ++plane) {
    const PlaneNormal& normal = view.normals[plane];
    const float second = Absolute(((normal.x * bounds.axes[1][0] + normal.y * bounds.axes[1][1]) + normal.z * bounds.axes[1][2]) * bounds.halfSize[1]);
    const float first = Absolute(((normal.x * bounds.axes[0][0] + normal.y * bounds.axes[0][1]) + normal.z * bounds.axes[0][2]) * bounds.halfSize[0]);
    const float third = Absolute(((normal.x * bounds.axes[2][0] + normal.y * bounds.axes[2][1]) + normal.z * bounds.axes[2][2]) * bounds.halfSize[2]);
    const float radius = (second + first) + third;
    const float distance =
      ((view.normals[plane].x * bounds.center[0] + view.normals[plane].y * bounds.center[1]) + view.normals[plane].z * bounds.center[2]) + view.planes[plane][3];

    if (!(distance > radius)) {
      const float negative = -radius;

      if (!(distance > negative)) {
        return MODEL_VIEW_OUTSIDE;
      }

      clipped = true;
    }
  }

  return clipped ? MODEL_VIEW_CLIPPED : MODEL_VIEW_INSIDE;
}

// INLINED
int ClassifyModelView(const OrientedBounds& bounds, const ModelViewPlanes& planes) {
  bool clipped = false;

  for (unsigned plane = 0; plane < 6; ++plane) {
    const PlaneNormal& normal = planes.normals[plane];
    const float second = Absolute(((bounds.axes[1][0] * normal.x + bounds.axes[1][1] * normal.y) + bounds.axes[1][2] * normal.z) * bounds.halfSize[1]);
    const float first = Absolute(((bounds.axes[0][0] * normal.x + bounds.axes[0][1] * normal.y) + bounds.axes[0][2] * normal.z) * bounds.halfSize[0]);
    const float third = Absolute(((bounds.axes[2][0] * normal.x + bounds.axes[2][1] * normal.y) + bounds.axes[2][2] * normal.z) * bounds.halfSize[2]);
    const float radius = (second + first) + third;
    const float distance =
      ((bounds.center[0] * normal.x + bounds.center[1] * normal.y) + bounds.center[2] * normal.z) + planes.planes[plane][3];

    if (!(distance > radius)) {
      const float negative = -radius;

      if (!(distance > negative)) {
        return MODEL_VIEW_OUTSIDE;
      }

      clipped = true;
    }
  }

  return clipped ? MODEL_VIEW_CLIPPED : MODEL_VIEW_INSIDE;
}

// INLINED
void DrawWorldModelLeaves(
  std::list<WorldSpatialTree*>& clipped, std::list<WorldSpatialTree*>& inside, const ModelViewPlanes& planes, const float* matrix, unsigned frame, int updates,
  GroundGeometry& ground, int* visibleRectangle
) {
  visibleRectangle[0] = visibleRectangle[1] = 999;
  visibleRectangle[2] = visibleRectangle[3] = 0;

  for (WorldSpatialTree* node : clipped) {
    for (C3dActor* model : node->objects) {
      if (model->renderFrame == frame) {
        continue;
      }

      const int visibility = ClassifyModelView(model->oriented, planes);

      if (updates > 0) {
        model->Update();
      }

      if (visibility == MODEL_VIEW_INSIDE || visibility == MODEL_VIEW_CLIPPED) {
        model->Draw(matrix, visibility == MODEL_VIEW_CLIPPED);
      }

      model->renderFrame = frame;
    }

    ground.DrawLit(matrix, node->groundCells, true);
    IncludeRectangle(node->groundCells, visibleRectangle);
  }

  for (WorldSpatialTree* node : inside) {
    for (C3dActor* model : node->objects) {
      if (updates > 0) {
        model->Update();
      }

      if (model->renderFrame != frame) {
        model->Draw(matrix, false);
        model->renderFrame = frame;
      }
    }

    ground.DrawLit(matrix, node->groundCells, false);
    IncludeRectangle(node->groundCells, visibleRectangle);
  }
}

// INLINED
static __forceinline int ClassifyViewPlanes(const OrientedBounds& bounds, const ModelViewPlanes& planes) {
  bool clipped = false;

  for (int plane = 0; plane < 6; ++plane) {
    const PlaneNormal& normal = planes.normals[plane];
    const float x = planes.planes[plane][0];
    const float y = normal.y;
    const float z = normal.z;
    const float second = Absolute(((bounds.axes[1][0] * x + bounds.axes[1][1] * y) + bounds.axes[1][2] * z) * bounds.halfSize[1]);
    const float first = Absolute(((bounds.axes[0][0] * x + bounds.axes[0][1] * y) + bounds.axes[0][2] * z) * bounds.halfSize[0]);
    const float third = Absolute(((bounds.axes[2][0] * x + bounds.axes[2][1] * y) + bounds.axes[2][2] * z) * bounds.halfSize[2]);
    const float radius = (second + first) + third;
    const float distance =
      ((bounds.center[0] * normal.x + bounds.center[1] * normal.y) + bounds.center[2] * normal.z) + planes.planes[plane][3];

    if (!(distance > radius)) {
      const float negative = -radius;

      if (!(distance > negative)) {
        return MODEL_VIEW_OUTSIDE;
      }

      clipped = true;
    }
  }

  return clipped ? MODEL_VIEW_CLIPPED : MODEL_VIEW_INSIDE;
}

// OFFSET: 0x00ADBA40
// FUNCTION: fn_45893
void WorldViewSpatial::ClearVisibility() {
  this->inside.erase(this->inside.begin(), this->inside.end());
  this->clipped.erase(this->clipped.begin(), this->clipped.end());
}

// OFFSET: 0x00ADC1E0
// FUNCTION: fn_17930
void CView::Render() {
  g_worldViewDrawn = 1;

  const float* matrix = this->frame.view.values;
  this->spatial.Collect(g_renderer->viewport.horizontal, g_renderer->viewport.vertical, matrix, this->scene->spatial);

  g_visibleMinY = 999;
  g_visibleMinX = 999;
  g_visibleMaxY = 0;
  g_visibleMaxX = 0;

  for (auto node = this->spatial.clipped.begin(); node != this->spatial.clipped.end(); ++node) {
    std::vector<C3dActor*>& objects = (*node)->objects;
    for (auto it = objects.begin(); it != objects.end(); ++it) {
      C3dActor* model = *it;
      if (model->renderFrame == g_renderer->frame) {
        continue;
      }

      const int visibility = ClassifyViewPlanes(model->oriented, this->spatial.planes);

      if (g_updateTick > 0) {
        model->Update();
      }

      switch (visibility) {
      case MODEL_VIEW_INSIDE:
        model->Draw(matrix, false);
        break;
      case MODEL_VIEW_CLIPPED:
        model->Draw(matrix, true);
        break;
      }

      model->renderFrame = g_renderer->frame;
    }

    (*node)->ground->DrawLit(matrix, (*node)->groundCells, true);

    if (g_visibleMinX > (*node)->groundCells[0]) {
      g_visibleMinX = (*node)->groundCells[0];
    }

    if (g_visibleMaxX < (*node)->groundCells[2]) {
      g_visibleMaxX = (*node)->groundCells[2];
    }

    if (g_visibleMinY > (*node)->groundCells[1]) {
      g_visibleMinY = (*node)->groundCells[1];
    }

    if (g_visibleMaxY < (*node)->groundCells[3]) {
      g_visibleMaxY = (*node)->groundCells[3];
    }
  }

  for (auto node = this->spatial.inside.begin(); node != this->spatial.inside.end(); ++node) {
    std::vector<C3dActor*>& objects = (*node)->objects;
    for (auto it = objects.begin(); it != objects.end(); ++it) {
      C3dActor* model = *it;
      if (g_updateTick > 0) {
        model->Update();
      }

      if (model->renderFrame != g_renderer->frame) {
        model->Draw(matrix, false);
        model->renderFrame = g_renderer->frame;
      }
    }

    (*node)->ground->DrawLit(matrix, (*node)->groundCells, false);

    if (g_visibleMinY > (*node)->groundCells[1]) {
      g_visibleMinY = (*node)->groundCells[1];
    }

    if (g_visibleMaxY < (*node)->groundCells[3]) {
      g_visibleMaxY = (*node)->groundCells[3];
    }

    if (g_visibleMinX > (*node)->groundCells[0]) {
      g_visibleMinX = (*node)->groundCells[0];
    }

    if (g_visibleMaxX < (*node)->groundCells[2]) {
      g_visibleMaxX = (*node)->groundCells[2];
    }
  }

  g_navigationManager.DrawRoute(matrix);

  if (g_groundOverlaySkip == 0) {
    this->scene->ground->DrawGrid(matrix, g_groundOverlayA, g_groundOverlayB, g_groundOverlayC);
  }

  if (g_session.homunAlive != 0 && g_session.homunEnemyX != 0 && g_session.homunEnemyY != 0) {
    this->scene->ground->DrawGrid(matrix, g_session.homunEnemyX, g_session.homunEnemyY, 0xfeff0000);
  }

  for (auto it = this->scene->objects.begin(); it != this->scene->objects.end(); ++it) {
    (*it)->Render(reinterpret_cast<std::intptr_t>(matrix));
  }

  g_effectMgr->Render();

  CRenderer* const renderer = g_renderer;
  const float y = this->camera.target.y - this->frame.eye.y;
  const float x = this->camera.target.x - this->frame.eye.x;
  const float z = this->camera.target.z - this->frame.eye.z;
  renderer->viewDirectionX = x;
  renderer->viewDirectionY = y;
  renderer->viewDirectionZ = z;
  const float inverseLength = 1.0f / SquareRoot(x * x + y * y + z * z);
  renderer->viewDirectionX *= inverseLength;
  renderer->viewDirectionY *= inverseLength;
  renderer->viewDirectionZ *= inverseLength;

  this->spatial.ClearVisibility();

  this->scene->ground->RenderLod(reinterpret_cast<int>(matrix));
}
