idf_component_register(SRCS "encoder.c"
                    REQUIRES driver  #esp_driver_gpio esp_driver_pcnt esp_driver_ledc
                    INCLUDE_DIRS "include" )
