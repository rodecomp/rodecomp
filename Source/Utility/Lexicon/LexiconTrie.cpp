#include "Utility/Lexicon/LexiconSerializer.h"

// OFFSET: 0x00AC3EB0
// FUNCTION: fn_45446
bool LexiconSerializer::Insert(const unsigned char* word, unsigned int length) {
  unsigned int index = 0;
  LexiconNode* node;

  if (length <= 0) {
    return false;
  }

  if (this->wordCount == 0) {
    this->root = new LexiconNode;
    this->root->sibling = this->root->child = nullptr;
    this->root->value = word[index];
    this->root->terminal = 0;
    this->nodeCount++;
  }

  node = this->root;
  while (index < length) {
  newLoop:
    if (node->value == word[index]) {
    charMatched:
      if (++index == length) {
        break;
      }

      if (node->child == nullptr || node->child->value > word[index]) {
        LexiconNode* created = new LexiconNode;
        this->nodeCount++;
        created->value = word[index];
        created->sibling = node->child;
        created->child = nullptr;
        created->terminal = 0;
        node->child = created;
        node = node->child;
        goto charMatched;
      }
      node = node->child;
      goto newLoop;
    } else if (node->sibling == nullptr || node->sibling->value > word[index]) {
      LexiconNode* created = new LexiconNode;
      this->nodeCount++;
      created->value = word[index];
      created->sibling = node->sibling;
      created->child = nullptr;
      created->terminal = 0;
      node->sibling = created;
      node = created;
      goto charMatched;
    }
    node = node->sibling;
    goto newLoop;
  }

  if (node->terminal) {
    return false;
  } else {
    node->terminal = 1;
    this->wordCount++;
  }
  return true;
}
