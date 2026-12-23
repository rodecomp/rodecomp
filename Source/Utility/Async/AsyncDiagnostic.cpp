#include "Utility/Async/AsyncDiagnostic.h"

struct TupleValStringDtor : std::_Tuple_val<std::string> {
  ~TupleValStringDtor();
};

// OFFSET: 0x005BA110
// FUNCTION: fn_52505
TupleValStringDtor::~TupleValStringDtor() {
}

struct TupleStringUintDtor : std::tuple<std::string, unsigned int> {
  ~TupleStringUintDtor();
};

// OFFSET: 0x005BA160
// FUNCTION: fn_52511
TupleStringUintDtor::~TupleStringUintDtor() {
}
