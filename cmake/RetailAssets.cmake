# Keep upstream storage code out of default builds. A source checkout can be supplied for
# offline builds; otherwise download an immutable revision, never an upstream branch.
set(WOWDECOMP_CASCLIB_SOURCE_DIR "" CACHE PATH "Existing CascLib source checkout")
if (NOT WOWDECOMP_CASCLIB_SOURCE_DIR)
    if (CMAKE_VERSION VERSION_LESS 3.14)
        message(FATAL_ERROR "Retail assets require CMake 3.14+ or WOWDECOMP_CASCLIB_SOURCE_DIR")
    endif ()
    include(FetchContent)
    FetchContent_Declare(wow_casclib
        URL https://codeload.github.com/ladislav-zezula/CascLib/zip/38a34665624b8775bb875274b36191b21c38d97b
        URL_HASH SHA256=1b59deebc82a4eb75c6e9ef463a7644b22231a4b3b0657ad9afe0dd5205fee3f
    )
    FetchContent_GetProperties(wow_casclib)
    if (NOT wow_casclib_POPULATED)
        FetchContent_Populate(wow_casclib)
    endif ()
    set(WOWDECOMP_CASCLIB_SOURCE_DIR "${wow_casclib_SOURCE_DIR}")
endif ()

# CoA: CDN misses read only their own bytes by HTTP range (docs/2026-12-09-retail-cdn-ranges.md).
# GIT_CEILING_DIRECTORIES keeps git apply from treating the source as part of the CoA64 checkout.
set(_casc_patch "${CMAKE_SOURCE_DIR}/cmake/casclib-range.patch")
get_filename_component(_casc_parent "${WOWDECOMP_CASCLIB_SOURCE_DIR}" DIRECTORY)
set(_casc_git ${CMAKE_COMMAND} -E env "GIT_CEILING_DIRECTORIES=${_casc_parent}" git apply --ignore-whitespace)
execute_process(COMMAND ${_casc_git} --reverse --check "${_casc_patch}" WORKING_DIRECTORY "${WOWDECOMP_CASCLIB_SOURCE_DIR}"
    RESULT_VARIABLE _casc_present OUTPUT_QUIET ERROR_QUIET)
if (NOT _casc_present EQUAL 0)
    execute_process(COMMAND ${_casc_git} "${_casc_patch}" WORKING_DIRECTORY "${WOWDECOMP_CASCLIB_SOURCE_DIR}" RESULT_VARIABLE _casc_applied)
    if (NOT _casc_applied EQUAL 0)
        message(FATAL_ERROR "Cannot apply cmake/casclib-range.patch to ${WOWDECOMP_CASCLIB_SOURCE_DIR}")
    endif ()
endif ()

set(CASC_BUILD_SHARED_LIB OFF CACHE BOOL "" FORCE)
set(CASC_BUILD_STATIC_LIB ON CACHE BOOL "" FORCE)
set(CASC_BUILD_TESTS OFF CACHE BOOL "" FORCE)
set(CASC_UNICODE OFF CACHE BOOL "" FORCE)
if (CMAKE_VERSION VERSION_GREATER_EQUAL 4.0)
    # Upstream still declares CMake 3.2; CMake 4 removed those compatibility policies.
    set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
endif ()
add_subdirectory("${WOWDECOMP_CASCLIB_SOURCE_DIR}" "${CMAKE_BINARY_DIR}/casclib" EXCLUDE_FROM_ALL)

add_library(RetailAssets STATIC
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/CascSource.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/DecodedCache.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/RetailModel.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/RetailWmo.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/RetailShader.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/ClientTables.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/Db2.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/Appearance.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/Compose.cpp"
    "${CMAKE_SOURCE_DIR}/Engine/Source/Retail/BusyNotice.cpp"
)
target_include_directories(RetailAssets PUBLIC "${CMAKE_SOURCE_DIR}")
target_compile_definitions(RetailAssets PUBLIC WOWDECOMP_RETAIL_ASSETS=1)
target_link_libraries(RetailAssets PRIVATE casc_static)

# CoA: the probe / test / download executables of the Esteria tree are not built here (Tools/RetailAssets keeps their sources)

# CoA: prefetches every customization asset of a retail race into the decoded cache (shipped in the release so players do not download)
add_executable(CdnAssetDownload EXCLUDE_FROM_ALL "${CMAKE_SOURCE_DIR}/Tools/RetailAssets/download.cpp")
target_link_libraries(CdnAssetDownload PRIVATE RetailAssets)
