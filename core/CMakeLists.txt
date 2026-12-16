# core/CMakeLists.txt

set(L_CORE "${PROJECT_NAME}_Core")

add_library(${L_CORE} OBJECT # <---  Important.  --->  
	src/application/application.cpp
    src/registry/registry.cpp
    src/client/client.cpp

    src/command/help.cpp
    src/command/version.cpp
    src/command/creator.cpp
    src/command/logo.cpp
    src/command/send.cpp
)

add_library(${PROJECT_NAME}::Core ALIAS ${L_CORE})

target_include_directories(${L_CORE}
    PUBLIC
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/application>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/registry>
        $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include/client>
        $<BUILD_INTERFACE:${CMAKE_BINARY_DIR}/${FILE_NAME}>
        $<INSTALL_INTERFACE:include>
)

