/*
The Pager doesn't care about the contents of the page; 
it only cares about the location (the page_id).
If you want page_id = 5, it calculates the offset: 5 * 4096 and reads from that exact spot in the file.
*/


#include <fstream>
#include "storage.hpp"

class Pager {
    std::fstream file;

public:
    Pager(const std::string& filename) {
        // Open file in binary mode
        file.open(filename, std::ios::in | std::ios::out | std::ios::binary | std::ios::app);
    }

    // Write a page to a specific index in the file
    void write_page(uint32_t page_id, const Page& page) {
        file.seekp(page_id * PAGE_SIZE, std::ios::beg);
        file.write(reinterpret_cast<const char*>(&page), PAGE_SIZE);
        file.flush(); // Ensure it hits the disk
    }

    // Read a page from a specific index
    void read_page(uint32_t page_id, Page& out_page) {
        file.seekg(page_id * PAGE_SIZE, std::ios::beg);
        file.read(reinterpret_cast<char*>(&out_page), PAGE_SIZE);
    }
};