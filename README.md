| Supported Targets | ESP32 | ESP32-C2 | ESP32-C3 | ESP32-C5 | ESP32-C6 | ESP32-C61 | ESP32-H2 | ESP32-H21 | ESP32-H4 | ESP32-P4 | ESP32-S2 | ESP32-S3 |
| ----------------- | ----- | -------- | -------- | -------- | -------- | --------- | -------- | --------- | -------- | -------- | -------- | -------- |

# FATFS minimal example

(See the README.md file in the upper level 'examples' directory for more information about examples.)

This example demonstrates the minimal setup required to store persistent data on SPI Flash using the FAT filesystem.
Beware that the minimal required size of the flash is 4 MB.
It uses the partition table csv-file
partitions_example.csv
The `ancor` class contains the key operations to be demonstrated. In `main`, this class is created using a smart pointer, and the pointer 
to this class is used to call the functions. For example, mounting the 1MB FAT filesystem on `data` using `fat_mount()`. Reading from and writing to a file is demonstrated using
 `readfile_linebyline()`, `read_numberElemts()`, `appendfilecontent()`, `append_struElemt()`, etc. 
The content is modified depending on the file’s contents. 
The demo provides an example of how the content of an existing file in IRAM can be modified after the program restarts.


## How to use example

### Build and flash

To run the example, type the following command:

```CMake
# CMake
idf.py -p PORT flash monitor
```

(To exit the serial monitor, type ``Ctrl-]``.)

See the Getting Started Guide for full steps to configure and use ESP-IDF to build projects.

## Example output
I (46) boot: Partition Table:
I (48) boot: ## Label            Usage          Type ST Offset   Length
I (55) boot:  0 nvs              WiFi data        01 02 00009000 00006000
I (61) boot:  1 phy_init         RF data          01 01 0000f000 00001000
I (68) boot:  2 factory          factory app      00 00 00010000 00200000
I (74) boot:  3 storage          Unknown data     01 81 00210000 00100000
I (81) boot: End of partition table

I (337) heap_init: Initializing. RAM available for dynamic allocation:
I (343) heap_init: At 3FFAE6E0 len 00001920 (6 KiB): DRAM
I (348) heap_init: At 3FFB4C18 len 0002B3E8 (172 KiB): DRAM
I (353) heap_init: At 3FFE0440 len 00003AE0 (14 KiB): D/IRAM
I (359) heap_init: At 3FFE4350 len 0001BCB0 (111 KiB): D/IRAM
I (364) heap_init: At 4008D8B4 len 0001274C (73 KiB): IRAM
I (371) spi_flash: detected chip: generic
I (373) spi_flash: flash io: dio
I (380) main_task: Started on CPU0
I (390) main_task: Calling app_main()
program little_fs: Mounting FAT filesystem
Filesystem mounted
String from ancor class: Hello from ancor class
Opening file if exists and reading content
filename: /spiflash/existenz.txt

File content from past runtime: the black brown fox jumps over the lazy dog
m_helpstring: the black brown fox jumps over the lazy dog
File content: the black brown fox jumps over the lazy dog- the black brown fox jumps over the lazy dog
File content is different from new content, writing to file
New file content to write: existenz.txt  the esp32 world is new and exciting

filename: /spiflash/existenz.txt
File written successfully
Function:  size_t ancor::read_numberElemts(const std::string&)
file size: 494 elements: 19
I (730) little_fs: Reading file
Opening file if exists and reading content
read by line: /spiflash/existenz.txt
File content from past runtime: the esp32 world is new and exciting
File content read by line: the esp32 world is new and exciting
Function:  bool ancor::append_struElemt(const std::string&, const elements_exist&)
Function:  elements_exist ancor::read_struElemts(const std::string&, std::vector<elementsInfo>&)
read elem.: 20
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
count: 020 flag: counter
size vElements: 20
I (920) little_fs: Unmounting FAT filesystem
I (1000) little_fs: Done
ancor destructor called
I (1000) main_task: Returned from app_main()


