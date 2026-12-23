add_executable(xrpld)
patch_nix_binary(xrpld)
set_target_properties(
    xrpld
    PROPERTIES RUNTIME_OUTPUT_DIRECTORY "${PROJECT_BINARY_DIR}"
)
# A parent project builds xrpld only on request.
if(NOT PROJECT_IS_TOP_LEVEL)
    set_target_properties(
        xrpld
        PROPERTIES EXCLUDE_FROM_ALL ON EXCLUDE_FROM_DEFAULT_BUILD ON
    )
endif()
# Slowest first, outside unity batches: Ninja starts equal-priority compiles in source order.
set(slowest_sources rpc/detail/ServerHandler.cpp)
if(tests)
    list(
        PREPEND slowest_sources
        "${PROJECT_SOURCE_DIR}/src/test/server/Server_test.cpp"
    )
endif()
target_sources(xrpld PRIVATE ${slowest_sources})
set_source_files_properties(
    ${slowest_sources}
    PROPERTIES SKIP_UNITY_BUILD_INCLUSION ON
)
file(GLOB_RECURSE sources CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/*.cpp")
target_sources(xrpld PRIVATE ${sources})
target_include_directories(xrpld PRIVATE "${PROJECT_SOURCE_DIR}/src")
target_link_libraries(xrpld PRIVATE xrpl.libxrpl rpcspec::rpcspec)
# GCC's array-bounds warning fires on UBSan's null-check paths in its std::string copy.
if(is_gcc AND SANITIZERS MATCHES "undefinedbehavior")
    set_source_files_properties(
        overlay/detail/PeerReservationTable.cpp
        PROPERTIES COMPILE_OPTIONS -Wno-array-bounds
    )
endif()

rpcspec_generate_instantiations(
    OUT_VAR rpcspec_instantiations
    VALUE_TYPE "::json::Value"
    VIEW_HEADER "xrpld/rpc/detail/JsonObjectView.hpp"
    HANDLERS
        account_channels
        account_currencies
        account_info
        account_lines
        account_nfts
        account_offers
        amm_info
        book_changes
        book_offers
        deposit_authorized
        get_aggregate_price
        ledger
        nft_offers_common
        transaction_entry
)
target_sources(xrpld PRIVATE ${rpcspec_instantiations})

if(tests)
    set_source_files_properties(
        app/main/Main.cpp
        PROPERTIES COMPILE_DEFINITIONS ENABLE_TESTS
    )
    # The legacy tests precompile jtx/Env.h in their own object library.
    file(
        GLOB_RECURSE sources
        CONFIGURE_DEPENDS
        "${PROJECT_SOURCE_DIR}/src/test/*.cpp"
    )
    # The slowest sources stay in xrpld, to start first.
    list(REMOVE_ITEM sources ${slowest_sources})
    add_library(xrpl.xrpld.legacy_tests OBJECT EXCLUDE_FROM_ALL ${sources})
    target_include_directories(
        xrpl.xrpld.legacy_tests
        PRIVATE "${PROJECT_SOURCE_DIR}/src"
    )
    target_link_libraries(
        xrpl.xrpld.legacy_tests
        PRIVATE xrpl.libxrpl rpcspec::rpcspec
    )
    target_compile_definitions(
        xrpl.xrpld.legacy_tests
        PRIVATE UNIT_TEST_REFERENCE_FEE=${UNIT_TEST_REFERENCE_FEE}
    )
    if(pch)
        target_precompile_headers(
            xrpl.xrpld.legacy_tests
            PRIVATE <test/jtx/Env.h>
        )
    endif()
    if(is_ci)
        set_source_files_properties(
            "${PROJECT_SOURCE_DIR}/src/test/beast/beast_io_latency_probe_test.cpp"
            PROPERTIES COMPILE_DEFINITIONS XRPL_RUNNING_IN_CI
        )
    endif()
    target_sources(xrpld PRIVATE $<TARGET_OBJECTS:xrpl.xrpld.legacy_tests>)
endif()

if(voidstar)
    target_compile_options(xrpld PRIVATE -fsanitize-coverage=trace-pc-guard)
    if(tests)
        target_compile_options(
            xrpl.xrpld.legacy_tests
            PRIVATE -fsanitize-coverage=trace-pc-guard
        )
    endif()
    # antithesis_instrumentation.h is not exported by antithesis-sdk-cpp.
    target_include_directories(
        xrpld
        SYSTEM
        PRIVATE "${PROJECT_SOURCE_DIR}/external/antithesis-sdk"
    )
endif()

# The xrpld headers are not in modules, so verify them against the executable.
xrpl_verify_headers(xrpld "${CMAKE_CURRENT_SOURCE_DIR}")
if(tests)
    xrpl_verify_headers(
        xrpl.xrpld.legacy_tests
        "${PROJECT_SOURCE_DIR}/src/test"
    )
endif()
