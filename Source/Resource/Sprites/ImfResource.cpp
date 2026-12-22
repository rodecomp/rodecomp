#include "Resource/Sprites/ImfResource.h"
#include "File/File.h"
#include "Resource/ResourceMgr.h"

// OFFSET: 0x007500B0
// FUNCTION: fn_45835
CImfRes::CImfRes() {
  for (int priority = 0; priority < 15; ++priority) {
    this->m_maxAction[priority] = 0;
    for (int action = 0; action < 104; ++action) {
      this->m_maxMotion[priority][action] = 0;
    }
  }
}

// OFFSET: 0x0074F0A0
// FUNCTION: fn_07924
CImfRes* CImfRes::Create() {
  return new CImfRes;
}

// OFFSET: 0x0074F190
// FUNCTION: fn_07925
bool CImfRes::Load(const char* name) {
  CFile file;
  float version;

  if (!file.Open(name, 0, true, false)) {
    return false;
  }

  file.Read(&version, 4);
  if (version < 1.01f) {
    return false;
  }

  int checksum;
  file.Read(&checksum, 4);

  int maxLayer;
  file.Read(&maxLayer, 4);

  for (int layer = 0; layer <= maxLayer; ++layer) {
    std::vector<ImfData> actions;

    int numAction;
    file.Read(&numAction, 4);
    this->m_maxAction[layer] = numAction;

    for (int action = 0; action < numAction; ++action) {
      ImfData data;

      int numMotion;
      file.Read(&numMotion, 4);
      this->m_maxMotion[layer][action] = numMotion;

      for (int motion = 0; motion < numMotion; ++motion) {
        int value;
        file.Read(&value, 4);
        data.priority.push_back(value);
        file.Read(&value, 4);
        data.cx.push_back(value);
        file.Read(&value, 4);
        data.cy.push_back(value);
      }

      actions.push_back(data);
    }

    this->m_imfData.push_back(actions);
  }

  file.Close();
  return true;
}

// INLINED
CImfRes::CImfRes(const char* extension, const char* prefix) {
  ResourceMgr::Instance().Register(extension, prefix, this);
}

// OFFSET: 0x0044CD20
// FUNCTION: fn_49047
// GLOBAL: gl_25557
CImfRes g_imfPrototype("imf", "imf\\");

// OFFSET: 0x00750360
// FUNCTION: fn_46566
ImfData::~ImfData() {
}

// OFFSET: 0x007503D0
// FUNCTION: fn_51844
int CImfRes::Checksum(int maxLayer) const {
  int* sums = new int[maxLayer];
  const int weight = maxLayer < 4 ? 2 : 1;
  int result = 0;

  for (int layer = 0; layer <= maxLayer; ++layer) {
    int total = 0;
    sums[layer] = 0;

    for (unsigned int action = 0; action < this->m_imfData[layer].size(); ++action) {
      for (unsigned int motion = 0; motion < this->m_imfData[layer][action].priority.size(); ++motion) {
        sums[layer] += this->m_imfData[layer][action].priority[motion];
        if (this->m_imfData[layer][action].cx[motion] != 0) {
          total += this->m_imfData[layer][action].cx[motion] * sums[layer];
        }
        if (this->m_imfData[layer][action].cy[motion] != 0) {
          total += this->m_imfData[layer][action].cy[motion] * sums[layer];
        }
      }
    }

    for (int digit = weight * maxLayer; digit >= 0; --digit) {
      sums[layer] *= 10;
    }

    sums[layer] += total;
    result += sums[layer];
  }

  return result;
}
