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
int g_groundOverlaySkip = 1;

// GLOBAL: gl_24783
int g_groundOverlayC = 0xAA55FFFF;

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
    const float second = Absolute(((normal.x * bounds.v.x + normal.y * bounds.v.y) + normal.z * bounds.v.z) * bounds.halfSize[1]);
    const float first = Absolute(((normal.x * bounds.u.x + normal.y * bounds.u.y) + normal.z * bounds.u.z) * bounds.halfSize[0]);
    const float third = Absolute(((normal.x * bounds.w.x + normal.y * bounds.w.y) + normal.z * bounds.w.z) * bounds.halfSize[2]);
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
    const float second = Absolute(((bounds.v.x * normal.x + bounds.v.y * normal.y) + bounds.v.z * normal.z) * bounds.halfSize[1]);
    const float first = Absolute(((bounds.u.x * normal.x + bounds.u.y * normal.y) + bounds.u.z * normal.z) * bounds.halfSize[0]);
    const float third = Absolute(((bounds.w.x * normal.x + bounds.w.y * normal.y) + bounds.w.z * normal.z) * bounds.halfSize[2]);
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
  WorldViewSpatial& spatial = this->spatial;
  spatial.Collect(g_renderer->viewport.horizontal, g_renderer->viewport.vertical, matrix, this->scene->spatial);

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

      const OrientedBounds& bounds = model->oriented;
      const ModelViewPlanes& planes = this->spatial.planes;
      bool clipped = false;
      bool outside = false;
      for (int plane = 0; plane < 6; ++plane) {
        const PlaneNormal& normal = planes.normals[plane];
        const float& x = spatial.planes.normals[plane].x;
        const float& y = normal.y;
        const float& z = normal.z;
        const auto& axis = bounds.v;
        const float& half0 = bounds.halfSize[0];
        const float& half1 = bounds.halfSize[1];
        const float& half2 = bounds.halfSize[2];
        const float second = Absolute(((axis.x * x + axis.y * y) + axis.z * z) * half1);
        const float first = Absolute(((bounds.u.x * x + bounds.u.y * y) + bounds.u.z * z) * half0);
        const float third = Absolute(((bounds.w.x * x + bounds.w.y * y) + bounds.w.z * z) * half2);
        const float radius = (second + first) + third;
        const float distance = ((bounds.center[0] * spatial.planes.normals[plane].x + bounds.center[1] * spatial.planes.normals[plane].y) + bounds.center[2] * spatial.planes.normals[plane].z) + spatial.planes.planes[plane][3];
        if (!(distance > radius)) {
          const float negative = -radius;
          if (!(distance > negative)) {
            outside = true;
            break;
          }
          clipped = true;
        }
      }
      const int visibility = outside ? MODEL_VIEW_OUTSIDE : (clipped ? MODEL_VIEW_CLIPPED : MODEL_VIEW_INSIDE);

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

  bool hasHomunTarget = g_session.homunAlive != 0 && g_session.homunEnemyX != 0 && g_session.homunEnemyY != 0;
  if (hasHomunTarget) {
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
  renderer->viewDirectionY = y;
  renderer->viewDirectionX = x;
  renderer->viewDirectionZ = z;
  const float inverseLength = 1.0f / SquareRoot(renderer->viewDirectionX * renderer->viewDirectionX + renderer->viewDirectionY * renderer->viewDirectionY + renderer->viewDirectionZ * renderer->viewDirectionZ);
  renderer->viewDirectionX *= inverseLength;
  renderer->viewDirectionY *= inverseLength;
  renderer->viewDirectionZ *= inverseLength;

  this->spatial.ClearVisibility();

  this->scene->ground->RenderLod(reinterpret_cast<int>(matrix));
}
