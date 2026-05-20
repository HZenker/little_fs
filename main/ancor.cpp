// ancor.cpp

#include "esp_log.h"
#include "esp_system.h"
#include "esp_vfs.h"
#include "esp_vfs_fat.h"
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_log.h"
#include "ancor.hpp"

#include "data_struct.hpp"

#include <cstring>
#include <fstream>
#include <iostream>
using namespace std;

//static char *TAG = "ANC";

// Handle of the wear levelling library instance
//static wl_handle_t s_wl_handle = WL_INVALID_HANDLE;

ancor::ancor(/* args */) : m_wl_handle(WL_INVALID_HANDLE), m_base_path("/spiflash"), m_helpstring("Hello from ancor class")
{
}

/*virtual*/ancor::~ancor() 
{
    cout << "ancor destructor called" << endl;
}

ancor *ancor::getInstance()
{
    static ancor instance;
    return &instance;
}

ancor::ancor(const ancor &other)
{
    cout << "ancor copy constructor called" << endl;
}

/**
 * @brief Mount FATFS filesystem located on "storage" partition in read-write mode, this is necessary after restart.
 * 
 * @param s_wl_handle as reference to return the handle .
 * @return esp_err_t 
 */
esp_err_t ancor::fat_mount(wl_handle_t& s_wl_handle)
{
    esp_vfs_fat_mount_config_t mount_config; 
    mount_config.max_files = 6;                 // Need at least 2 files to run the example (one for writing, one for reading)
    mount_config.format_if_mount_failed = true; // For the sake of example, always try to format if mount fails.
    mount_config.allocation_unit_size = CONFIG_WL_SECTOR_SIZE;  // 4096 
    mount_config.use_one_fat = false;                           // For the sake of example, use 2 FAT tables for better reliability.   

    // Mount FATFS filesystem located on "storage" partition in read-write mode
    esp_err_t err = esp_vfs_fat_spiflash_mount_rw_wl(m_base_path.c_str(), "storage", &mount_config, &m_wl_handle);
    s_wl_handle = m_wl_handle;
    if (err != ESP_OK) {
        cout << "Failed to mount FATFS (" << esp_err_to_name(err) << ")" << endl;
        return err;
    }
    return ESP_OK;
}

/**
 * @brief Get member 'm_helpstring' from ancor class.
 * 
 * @return string 
 */
string ancor::getString()
{
    return m_helpstring;
}

/**
 * @brief Open file if exists and read content (single line pattern), check if it exists after mounting FATFS, this is necessary after restart.
 * 
 * @param filename 
 * @return string 
 */
string ancor::verfyfilecontent(const string& filename,string& sline) noexcept
{
    cout << "Opening file if exists and reading content" << endl;
    //const char *file_name = "/spiflash/filname.cstr()";
    //const char *filename_cstr = m_base_path.c_str() + filename.c_str();
    string sfilename{ m_base_path + "/" + filename };
    cout << "filename: " << sfilename << endl;
    string line;
    ifstream filein(sfilename,ios::in);          // open for reading
    if(filein.is_open()) {
        //this is incorrect line is nullptr after loosing scope of function.
        /*while(getline(filein, line)) {
            cout << "File content from past runtime: " << line <<endl;
        }*/
        // correct way to read single line content from file, this is necessary after restart.
        getline(filein, line);
        cout << "File content from past runtime: " << line << endl;
        sline = line;
        filein.close();
    } else {
        cout << "File doesn't exist, should create it" << endl;
    }
    //line = sline;
    m_helpstring = line;
    cout << "m_helpstring: " << m_helpstring << endl;
    return line;
}

/**
 * @brief Write content to file. in a single line pattern.
 * 
 * @param filename // as reference.
 * @param content  // as reference for writing content to file.
 * @return true 
 * @return false 
 */
bool ancor::writefilecontent(const string& filename, const string& content) noexcept
{
    string sfilename{ };
    sfilename = m_base_path + "/" + filename ;
    cout << "filename: " << sfilename << endl;
    ofstream fileout(sfilename, ios::out);
    if (fileout.is_open()) {
        fileout << content;
        fileout.close();
        return true;
    } else {
        cout << "Failed to open file for writing" << endl;
        return false;
    }
}

/**
 * @brief Open file if exists and read content by line, check if it exists after mounting FATFS, this is necessary after restart.
 * 
 * @param filename 
 * @return std::vector<string> 
 */
std::vector<std::string> ancor::readfile_linebyline(const string& filename) noexcept
{
    cout << "Opening file if exists and reading content" << endl;
    string sfilename{ m_base_path + "/" + filename };
    cout << "read by line: " << sfilename << endl;
    vector<string> vString;  
    string sline{};
    ifstream filein(sfilename,ios::in);          // open for reading
    if(filein.is_open()) {
        while(getline(filein, sline)) {
            cout << "File content from past runtime: " << sline <<endl;
            vString.push_back(sline);
        }
        filein.close();
    } else {
        cout << "File doesn't exist" << endl;
    }
    return vString;
}

/**
 * @brief Open file if exists and append content to file, check if it exists after mounting FATFS, this is necessary after restart.
 * 
 * @param filename 
 * @param content 
 * @return true 
 * @return false 
 */
bool ancor::appendfilecontent(const string& filename, const string& content) noexcept
{
    string sfilename{ };
    sfilename = m_base_path + "/" + filename ;
    cout << "filename: " << sfilename << endl;
    ofstream fileout(sfilename, ios::app);          // append flag
    if (fileout.is_open()) {
        fileout << content;
        fileout.close();
        return true;
    } else {
        cout << "Failed to open file for appending" << endl;
        return false;
    }
}

size_t ancor::read_numberElemts(const string& filename) noexcept
{
    string info = __PRETTY_FUNCTION__;
    cout << "Function:  " << info << endl;
    string sfilename{ };
    //elements_exist data{};
    sfilename = m_base_path + "/" + filename ;                         // the m_base_path is the spiflash
    std::ifstream inFile(sfilename, std::ios::binary | std::ios::ate); // jump to the file end pos
    if (!inFile) 
        return 0;
    std::streamsize fileSize = inFile.tellg();          // deliver file size
    size_t count = fileSize / sizeof(elements_exist);   // calculate number of data elements
    cout << "file size: " << fileSize << " elements: " << count << endl;
    
    inFile.close();
    return count;
}

elements_exist ancor::read_struElemts(const string& filename, std::vector<elements_exist>& exdta) noexcept
{
    string info = __PRETTY_FUNCTION__;
    cout << "Function:  " << info << endl;
    if(!exdta.empty()) { exdta.clear(); }
    elements_exist data{};

    string sfilename{ };
    sfilename = m_base_path + "/" + filename ;                         // the m_base_path is the spiflash
    std::ifstream inFile(sfilename, std::ios::binary | std::ios::ate); // jump to the file end pos
     if (!inFile) return {};
    std::streamsize fileSize = inFile.tellg();          // deliver file size
    size_t count = fileSize / sizeof(elements_exist);   // calculate number of data elements
    inFile.seekg(0, std::ios::beg);                     // back to 0 position of this file
    exdta.resize(count);                                // resize the vector

    inFile.read(reinterpret_cast<char*>(exdta.data()), fileSize);
    cout << "read elem.: " << exdta.size() << endl;
    data = exdta.at(exdta.size()- 1);                   // exdta.back();
    inFile.close();
    for(elements_exist ee: exdta) {
        cout << "count: " << std::setw(3) << std::setfill('0') << count << " flag: " << ee.flag << "\n";
       
    }
    //std::ifstream inFile(sfilename, std::ios::binary );
    /*do {
        inFile.read(reinterpret_cast<char*>(&data),sizeof(elements_exist) );
        exdta.emplace_back(data);
    } while (inFile);*/
    return data;
}

bool ancor::append_struElemt(const string& filename, const elements_exist& vexdta)
{
    string info = __PRETTY_FUNCTION__;
    cout << "Function:  " << info << endl;
    bool breturn{false};
    string sfilename{ };
    sfilename = m_base_path + "/" + filename ;

    std::ofstream outFile(sfilename,std::ios::binary | std::ios::app);
    if(outFile.is_open()) {
        outFile.write(reinterpret_cast<const char*>(&vexdta), sizeof(elements_exist));
        outFile.close();
        breturn = true;
    } 
    return breturn;
}