add_library(XvidDecoder SHARED
    XvidDecoder.cpp
    XvidDecoder.def
)

set_target_properties(XvidDecoder PROPERTIES
    OUTPUT_NAME XvidDecoder
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin/Win
)

foreach (config ${CMAKE_CONFIGURATION_TYPES} ${CMAKE_BUILD_TYPE})
    string(TOUPPER ${config} config)
    set_target_properties(XvidDecoder PROPERTIES RUNTIME_OUTPUT_DIRECTORY_${config} ${CMAKE_SOURCE_DIR}/bin/Win)
endforeach ()

target_include_directories(XvidDecoder
    PRIVATE
        ${CMAKE_SOURCE_DIR}
        ${CMAKE_SOURCE_DIR}/ThirdParty/xvidcore/include
)

# CoA64: the prebuilt xvidcore is not in the repo; without it (GitHub's build) a stub links, decoding nothing.
set(XVIDCORE_LIB ${CMAKE_SOURCE_DIR}/ThirdParty/xvidcore/lib/x64/libxvidcore.lib)
if (EXISTS ${XVIDCORE_LIB})
    target_link_libraries(XvidDecoder PRIVATE ${XVIDCORE_LIB})
else ()
    message(WARNING "XvidDecoder: ${XVIDCORE_LIB} is missing; XvidDecoder.dll is a stub that plays no videos")
    target_sources(XvidDecoder PRIVATE XvidStub.c)
endif ()

target_compile_options(XvidDecoder
    PRIVATE
        $<$<CONFIG:Debug>:/MD>
)
