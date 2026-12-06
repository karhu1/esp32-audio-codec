# Historical Opus component comparison: current benchmark harness only.
idf_component_register(SRCS "opus_benchmark_main.c"
                    INCLUDE_DIRS "."
                    PRIV_REQUIRES opus esp_timer ccomp_timer)

# Older Opus headers trigger an irrelevant comma-expression warning in the unused handoff path.
if(NOT CMAKE_BUILD_EARLY_EXPANSION)
    target_compile_options(${COMPONENT_LIB} PRIVATE -Wno-unused-value)
endif()
