#include <cstdint>
#include <cstdlib>

struct BufferStorage {
  /* 0000 */ void* data;
  /* 0004 */ int capacity;
  /* 0008 */ int size;

  ~BufferStorage();
};

struct BufferStorageOwner {
  /* 0000 */ unsigned char unknown_0000[0x20];
  /* 0020 */ BufferStorage storage;

  ~BufferStorageOwner();
};

// OFFSET: 0x004D2BE0
// FUNCTION: fn_52501
BufferStorage::~BufferStorage() {
  if (this->data != nullptr) {
    std::free(this->data);
    this->data = nullptr;
  }
  this->size = 0;
  this->capacity = 0;
}

// OFFSET: 0x004D2C40
// FUNCTION: fn_52502
BufferStorageOwner::~BufferStorageOwner() {
}

// OFFSET: 0x004D2D50
// FUNCTION: fn_00161
int PriceCommission(std::int64_t price) {
  return price < 10000001 ? 0 : 5;
}
