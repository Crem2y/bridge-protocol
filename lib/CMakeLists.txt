add_subdirectory(bridge_protocol)

add_library(lib INTERFACE)

target_link_libraries(lib INTERFACE
    bridge_protocol
)