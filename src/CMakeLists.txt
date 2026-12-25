add_library(bridge_protocol INTERFACE)

target_sources(bridge_protocol INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/bridge_protocol.c
#     ${CMAKE_CURRENT_LIST_DIR}/bridge_control.c
)

target_include_directories(bridge_protocol INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)
