#ifndef META_META_HPP
#define META_META_HPP

#include "include/common.hpp"
#include "sql/catalog.hpp"

struct Metadata {
  u8 root_page_id = 0;
  u8 next_page_id = 0;
  u8 catalog_page_id = 0;
  Catalog catalog;
};

Page convertMetadataToPage(const Metadata &metadata);
Metadata convertPageToMetadata(const Page &page);

#endif