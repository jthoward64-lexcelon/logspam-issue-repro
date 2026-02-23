# Collect source files
file(GLOB_RECURSE srcs "main.c" "src/**/*.c")

idf_component_register(SRCS "${srcs}"
                        INCLUDE_DIRS "src"
                    )


target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:C>:-fblocks>)
target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:C>:-std=gnu23>)
target_compile_options(${COMPONENT_LIB} PRIVATE $<$<COMPILE_LANGUAGE:CXX>:-std=gnu++17>)
