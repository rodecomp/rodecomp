#include "UI/Lists/TableBox.h"

// OFFSET: 0x0086C120
// FUNCTION: fn_11021
TableBox::TableBox() : UIWindow(0), unknown_007C(), borderColor(0xFFFFFF) {
}

// OFFSET: 0x0086EE30
// FUNCTION: fn_11084
UITableBox::UITableBox() : UIWindow(0) {
}

// OFFSET: 0x008A2790
// FUNCTION: fn_51545
void UITableBox::CreateCells(int columns, int rows) {
  const int cellWidth = this->geometry.width / columns;
  const int cellHeight = this->geometry.height / rows;
  for (int row = 0; row < rows; ++row) {
    for (int column = 0; column < columns; ++column) {
      TableBox* cell = new TableBox();
      cell->SetSize(cellWidth, cellHeight);
      cell->Move(column * cellWidth, row * cellHeight);
      this->AddChild(cell);
    }
  }
  this->Invalidate();
}
