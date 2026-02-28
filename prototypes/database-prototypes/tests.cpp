#include <iostream>
#include <cstring>
#include "storage.hpp"
#include "Pager.cpp" 

int main() {
    // 1. Initialize the Pager (this creates 'test.db')
    Pager db("test.db");

    // 2. Prepare a page to write
    Page p;
    p.header.page_id = 5;
    p.header.num_items = 1;
    // Fill the data area with a simple test string
    std::string msg = "Data Engineering is cool!";
    std::memcpy(p.data, msg.c_str(), msg.length() + 1);

    // 3. Write it to disk
    db.write_page(5, p);
    std::cout << "Successfully wrote to Page 5." << std::endl;

    // 4. Read it back to verify
    Page result;
    db.read_page(5, result);

    std::cout << "Read back Page ID: " << result.header.page_id << std::endl;
    std::cout << "Content: " << (char*)result.data << std::endl;

    return 0;
}