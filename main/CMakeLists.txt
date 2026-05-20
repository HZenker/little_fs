idf_component_register(SRCS "fatfs_main.cpp" "ancor.cpp"
                    PRIV_REQUIRES vfs 
                    fatfs 
                    spi_flash 
                    #pthread 
                    esp_driver_pcnt 
                    esp_driver_gpio 
                    esp_timer
                    INCLUDE_DIRS "." "include")

target_compile_options(${COMPONENT_LIB} PRIVATE -fpermissive)