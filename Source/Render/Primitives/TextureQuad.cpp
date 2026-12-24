#include "Client/Mode/CMode.h"
#include "Contents/Map/MapSkyMgr.h"
#include "Render/Primitives/RenderPrimitivePool.h"
#include "Render/Primitives/RenderQueues.h"
#include "Render/Renderer.h"
#include "Render/Primitives/TextureQuad.h"
#include "Render/Textures/Texture.h"
#include "Utility/Math/AffineMatrix.h"

#include <windows.h>

// GLOBAL: gl_24520
float g_depthStart;
// GLOBAL: gl_24521
float g_depthEnd;
