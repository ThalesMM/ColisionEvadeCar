idf_component_register(SRCS "blink_example_main.c" 
                        REQUIRES motor ultrasonico buzzLed control encoder
                       INCLUDE_DIRS "." )
