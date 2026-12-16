# cmake/install.cmake

if(CMAKE_INSTALL_PREFIX_INITIALIZED_TO_DEFAULT)
    set(CMAKE_INSTALL_PREFIX "/usr/local/bin/" CACHE PATH "Prefixo de instalacao" FORCE)
endif()

include(GNUInstallDirs)

install(TARGETS ${PROJECT_NAME}
    RUNTIME DESTINATION "."
)

install(FILES ${CMAKE_SOURCE_DIR}/${SERVICE_FILE}/${PROJECT_NAME}.service
    DESTINATION "/etc/systemd/system/"
)
