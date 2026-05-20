#ifndef ANCOR_HPP_
#define ANCOR_HPP_

extern "C" {
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "data_struct.hpp"
}

#include <sys/time.h>
#include <iostream>
#include <fstream>
#include <thread>
#include <mutex>
#include <algorithm>
#include <chrono>
#include <memory>
#include <string>
#include <sstream>
#include <vector>
using namespace std;

#ifdef __cplusplus
extern "C" {
#endif
class ancor
{
private:
    /* data */
    wl_handle_t m_wl_handle;
    string      m_base_path;
    string      m_helpstring;

public:
    ancor(/* args */) ;
    virtual ~ancor();
    ancor *getInstance();
    ancor(const ancor &other);  

    esp_err_t   fat_mount(wl_handle_t& s_wl_handle);
    string      getString();
    string      verfyfilecontent(const string& filename,string& sline) noexcept;
    bool        writefilecontent(const string& filename, const string& content) noexcept;
    std::vector<string> readfile_linebyline(const string& filename) noexcept;
    bool        appendfilecontent(const string& filename, const string& content) noexcept;

    //bool        read_struElemts(const string& filename, elementsInfo& ei) noexcept;
    size_t          read_numberElemts(const string& filename) noexcept;
    elements_exist  read_struElemts(const string& filename, std::vector<elements_exist>& vexdta) noexcept;
    bool            append_struElemt(const string& filename, const elements_exist& exdta);
};

#ifdef __cplusplus
}
#endif

#endif /* ANCOR_HPP_ */