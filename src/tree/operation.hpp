
#ifndef TREE_OPERATION_HPP
#define TREE_OPERATION_HPP

#include "bplustree/bplustree.hpp"
#include "include/common.hpp"
#include "storage/page.hpp"

#include <optional>
#include <vector>

struct RecursiveInsert {
  u8 right_page_id = 0;
  std::vector<u8> separator_key;
};

RecursiveInsert splitLeaf(u8 page_id, BPlusTree &bpt);
RecursiveInsert splitInternal(u8 page_id, BPlusTree &bpt);

void insert(u8 &root_page_id, const KV &kv);
RecursiveInsert insertRecursive(u8 page_id, const KV &kv);

bool update(u8 page_id, const KV &kv);
bool remove(u8 page_id, const std::vector<u8> &key);

std::optional<KV> search(u8 page_id, const std::vector<u8> &key);
std::vector<KV> scan(u8 page_id);

#endif
