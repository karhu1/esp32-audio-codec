# Historical Micro-Opus comparison using the standardized benchmark harness.
idf_component_register(SRCS "opus_benchmark_main.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES esphome__micro-opus esp_timer ccomp_timer)

# The historical Opus headers trigger a false-positive comma-expression warning
# in the unused handoff path.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-value)
endif()
