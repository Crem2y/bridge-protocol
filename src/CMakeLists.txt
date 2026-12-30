add_library(bridge_protocol INTERFACE)

target_sources(bridge_protocol INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}/bridge_protocol.cpp
#     ${CMAKE_CURRENT_LIST_DIR}/bridge_control.cpp
)

target_include_directories(bridge_protocol INTERFACE
    ${CMAKE_CURRENT_LIST_DIR}
)
