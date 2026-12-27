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
#include "Contents/World/WorldModelLoading.h"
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
}

// OFFSET: 0x00ADB7F0
// FUNCTION: fn_17922
int WorldViewSpatial::ClassifyOriented(const OrientedBounds& bounds) const {
  const ModelViewPlanes& view = this->planes;
  bool clipped = false;

  for (int plane = 0; plane < 6; ++plane) {
    const vector3d& normal = view.normals[plane];
    const float radius = Absolute(bounds.halfSize.x * normal.DotProduct(bounds.u)) + Absolute(bounds.halfSize.y * normal.DotProduct(bounds.v)) +
                         Absolute(bounds.halfSize.z * normal.DotProduct(bounds.w));
    const float distance = normal.x * bounds.center.x + normal.y * bounds.center.y + normal.z * bounds.center.z + view.planes[plane][3];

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
        const vector3d& normal = planes.normals[plane];
        const float& x = spatial.planes.normals[plane].x;
        const float& y = normal.y;
        const float& z = normal.z;
        const auto& axis = bounds.v;
        const float& half0 = bounds.halfSize.x;
        const float& half1 = bounds.halfSize.y;
        const float& half2 = bounds.halfSize.z;
        const float second = Absolute(((axis.x * x + axis.y * y) + axis.z * z) * half1);
        const float first = Absolute(((bounds.u.x * x + bounds.u.y * y) + bounds.u.z * z) * half0);
        const float third = Absolute(((bounds.w.x * x + bounds.w.y * y) + bounds.w.z * z) * half2);
        const float radius = (second + first) + third;
        const float distance = ((bounds.center.x * spatial.planes.normals[plane].x + bounds.center.y * spatial.planes.normals[plane].y) +
                                bounds.center.z * spatial.planes.normals[plane].z) +
                               spatial.planes.planes[plane][3];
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
  const float inverseLength = 1.0f / SquareRoot(
                                       renderer->viewDirectionX * renderer->viewDirectionX + renderer->viewDirectionY * renderer->viewDirectionY +
                                       renderer->viewDirectionZ * renderer->viewDirectionZ
                                     );
  renderer->viewDirectionX *= inverseLength;
  renderer->viewDirectionY *= inverseLength;
  renderer->viewDirectionZ *= inverseLength;

  this->spatial.ClearVisibility();

  this->scene->ground->RenderLod(reinterpret_cast<int>(matrix));
}

// OFFSET: 0x00ACB6C0
// FUNCTION: fn_17705
void CWorld::FinishModelLoading() {
  if (hObject) {
    WaitForSingleObject(hObject, INFINITE);
    CloseHandle(hObject);
    hObject = nullptr;
  }

  g_deferredWorldModels.clear();
  this->pending = 0;
}

