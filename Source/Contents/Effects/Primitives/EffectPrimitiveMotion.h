#ifndef RAGNAROK_SOURCE_CONTENTS_EFFECTS_PRIMITIVES_EFFECTPRIMITIVEMOTION_H
#define RAGNAROK_SOURCE_CONTENTS_EFFECTS_PRIMITIVES_EFFECTPRIMITIVEMOTION_H

struct RagEffectFaceVertex;
struct matrix;
struct vector3d;

RagEffectFaceVertex TransformVert(const matrix& view, const vector3d& position);

#endif
