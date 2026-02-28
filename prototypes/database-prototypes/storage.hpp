#pragma once

#include <cstdint>
#include <cstddef>

const size_t PAGE_SIZE = 4096;


// Header- Meta data of page
struct PageHeader {
    uint32_t page_id;    // which page is this ? (0,1,2,.....)
    uint32_t num_items; // How many records are inside?
};

// The Page itself 4 kb of space
struct Page{
    PageHeader header;
    uint8_t data[PAGE_SIZE - sizeof(PageHeader)];
};


