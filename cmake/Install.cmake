#[===================================================================[
   Install rules for libxrpl and, in a top-level build, xrpld.
#]===================================================================]

include_guard(GLOBAL)
include(GNUInstallDirs)

install(TARGETS xrpl.libpb xrpl.libxrpl COMPONENT development)
install(
    DIRECTORY "${PROJECT_SOURCE_DIR}/include/xrpl"
    TYPE INCLUDE
    COMPONENT development
)

# A parent project installs only the library.
if(NOT TARGET xrpld OR NOT PROJECT_IS_TOP_LEVEL)
    return()
endif()

install(TARGETS xrpld COMPONENT runtime)
install(
    FILES "${PROJECT_SOURCE_DIR}/cfg/xrpld-example.cfg"
    DESTINATION "${CMAKE_INSTALL_SYSCONFDIR}/xrpld"
    RENAME xrpld.cfg
    COMPONENT runtime
)
install(
    FILES "${PROJECT_SOURCE_DIR}/cfg/validators-example.txt"
    DESTINATION "${CMAKE_INSTALL_SYSCONFDIR}/xrpld"
    RENAME validators.txt
    COMPONENT runtime
)
