cmake_minimum_required(VERSION 3.10)

project(mdsplus-treefile-pelican LANGUAGES C)

set(CMAKE_C_STANDARD 11)
set(CMAKE_C_STANDARD_REQUIRED ON)
add_compile_definitions(_LARGEFILE_SOURCE _LARGEFILE64_SOURCE _FILE_OFFSET_BITS=64)

# libfdpio2 provides the fdpio_* transport API + <fdpio.h>.
find_package(PkgConfig REQUIRED)
pkg_check_modules(FDPIO2 REQUIRED fdpio2)

# The shared object name MUST be libMdsTreeFilePELICAN.so: MDSplus' treeshr
# loads a backend for scheme "pelican://" by the image name "MdsTreeFilePELICAN"
# (it prepends "lib" and appends the platform suffix), so do not rename it.
add_library(MdsTreeFilePELICAN SHARED src/MdsTreeFilePelican.c)

target_include_directories(MdsTreeFilePELICAN
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include   # vendored treefileio.h
        ${FDPIO2_INCLUDE_DIRS}
)

target_link_directories(MdsTreeFilePELICAN PRIVATE ${FDPIO2_LIBRARY_DIRS})
target_link_libraries(MdsTreeFilePELICAN PRIVATE ${FDPIO2_LIBRARIES})

# Hidden by default so only the FileIo entry point (annotated
# __attribute__((visibility("default"))) in the source) is exported.
set_target_properties(MdsTreeFilePELICAN PROPERTIES
    C_VISIBILITY_PRESET hidden
    PREFIX "lib"
)

# Install next to the MDSplus libraries; MDSplus' loader searches
# MDSPLUS_LIBRARY_PATH / the dynamic loader path / <prefix>/lib.
install(TARGETS MdsTreeFilePELICAN LIBRARY DESTINATION lib)
