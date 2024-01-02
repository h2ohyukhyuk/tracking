cmake_minimum_required(VERSION 3.10.0)

project(Tracker)

message(STATUS "CMAKE_MODULE_PATH: ${CMAKE_MODULE_PATH}")
message(STATUS "CMAKE_PREFIX_PATH: ${CMAKE_PREFIX_PATH}")
message(STATUS "CMAKE_FIND_PACKAGE_REDIRECTS_DIR: ${CMAKE_FIND_PACKAGE_REDIRECTS_DIR}")


find_package(GTest CONFIG REQUIRED)

if ( GTest_FOUND )
    message( STATUS "GTest found" )
    message( STATUS "GTest version : ${GTest_VERSION}" )
    message( STATUS "GTest directory path ${GTest_DIR}" )
    message( STATUS "GTest conf path ${GTest_CONFIG}" )
else()
    message( WARNING "GTest package not found")
endif()

find_package(Protobuf CONFIG REQUIRED)
if ( Protobuf_FOUND )
    message( STATUS "Protobuf found" )
    message( STATUS "Protobuf version : ${Protobuf_VERSION}" )
    message( STATUS "Protobuf directory path ${Protobuf_DIR}" )
    message( STATUS "Protobuf conf path ${Protobuf_CONFIG}" )

    #include("${Protobuf_DIR}/protobuf-config.cmake")
    include("${Protobuf_DIR}/protobuf-module.cmake")
    #include("${Protobuf_DIR}/protobuf-options.cmake")
    #include("${Protobuf_DIR}/protobuf-targets.cmake")

    message( STATUS "Protobuf include path : ${Protobuf_INCLUDE_DIRS}" )
    message( STATUS "Protobuf libraries : ${Protobuf_LIBRARIES}" )
    include_directories(${Protobuf_INCLUDE_DIRS})
else()
    message( WARNING "Protobuf package not found -> specify search path via PROTOBUF_ROOT variable")
endif()

find_package(absl CONFIG REQUIRED)
if (absl_FOUND)
    message( STATUS "absl found")
    message( STATUS "absl version: ${absl_VERSION}")
    message( STATUS "absl directory: ${absl_DIR}")
    
    set(absl_INCLUDE_DIRS "${absl_DIR}/include")
    set(absl_LIBS absl::log absl::strings)
# absl::atomic_hook absl::errno_saver absl::log_severity absl::no_destructor 
# absl::nullability absl::raw_logging_internal absl::spinlock_wait absl::config 
# absl::dynamic_annotations absl::core_headers absl::malloc_internal 
# absl::base_internal absl::base absl::throw_delegate absl::exception_testing 
# absl::pretty_function absl::exception_safety_testing absl::atomic_hook_test_helper 
# absl::spinlock_test_common absl::endian absl::scoped_set_env absl::strerror 
# absl::fast_type_id absl::prefetch absl::algorithm absl::algorithm_container absl::cleanup_internal 
# absl::cleanup absl::btree absl::btree_test_common absl::compressed_tuple absl::fixed_array 
# absl::inlined_vector_internal absl::inlined_vector absl::test_allocator 
# absl::test_instance_tracker absl::flat_hash_map absl::flat_hash_set 
# absl::node_hash_map absl::node_hash_set absl::container_memory absl::hash_function_defaults 
# absl::hash_generator_testing absl::hash_policy_testing absl::hash_policy_traits 
# absl::common_policy_traits absl::hashtablez_sampler absl::hashtable_debug 
# absl::hashtable_debug_hooks absl::node_slot_policy absl::raw_hash_map absl::container_common 
# absl::raw_hash_set absl::layout absl::tracked absl::unordered_map_constructor_test 
# absl::unordered_map_lookup_test absl::unordered_map_members_test absl::unordered_map_modifiers_test 
# absl::unordered_set_constructor_test absl::unordered_set_lookup_test 
# absl::unordered_set_members_test absl::unordered_set_modifiers_test 
# absl::crc_cpu_detect absl::crc_internal absl::crc32c absl::non_temporal_arm_intrinsics 
# absl::non_temporal_memcpy absl::crc_cord_state absl::stacktrace absl::symbolize 
# absl::examine_stack absl::failure_signal_handler absl::debugging_internal 
# absl::demangle_internal absl::leak_check absl::stack_consumption 
# absl::debugging absl::flags_path_util absl::flags_program_name absl::flags_config 
# absl::flags_marshalling absl::flags_commandlineflag_internal 
# absl::flags_commandlineflag absl::flags_private_handle_accessor absl::flags_reflection 
# absl::flags_internal absl::flags absl::flags_usage_internal absl::flags_usage 
# absl::flags_parse absl::any_invocable absl::bind_front absl::function_ref 
# absl::overload absl::hash absl::hash_testing absl::spy_hash_state absl::city 
# absl::low_level_hash absl::log_internal_check_impl absl::log_internal_check_op 
# absl::log_internal_conditions absl::log_internal_config absl::log_internal_flags 
# absl::log_internal_format absl::log_internal_globals absl::log_internal_log_impl 
# absl::log_internal_proto absl::log_internal_message absl::log_internal_log_sink_set 
# absl::log_internal_nullguard absl::log_internal_nullstream absl::log_internal_strip 
# absl::log_internal_test_actions absl::log_internal_test_helpers absl::log_internal_test_matchers 
# absl::log_internal_voidify absl::log_internal_append_truncated absl::absl_check absl::absl_log 
# absl::check absl::die_if_null absl::log_flags absl::log_globals absl::log_initialize 
# absl::log absl::log_entry absl::log_sink absl::log_sink_registry absl::log_streamer 
# absl::scoped_mock_log absl::log_internal_structured absl::log_structured absl::vlog_config_internal 
# absl::absl_vlog_is_on absl::vlog_is_on absl::log_internal_fnmatch absl::memory 
# absl::type_traits absl::meta absl::bits absl::int128 absl::numeric absl::numeric_representation 
# absl::sample_recorder absl::exponential_biased absl::periodic_sampler absl::random_random 
# absl::random_bit_gen_ref absl::random_internal_mock_helpers absl::random_internal_mock_overload_set 
# absl::random_mocking_bit_gen absl::random_distributions absl::random_seed_gen_exception 
# absl::random_seed_sequences absl::random_internal_traits absl::random_internal_distribution_caller 
# absl::random_internal_fast_uniform_bits absl::random_internal_seed_material 
# absl::random_internal_pool_urbg absl::random_internal_explicit_seed_seq 
# absl::random_internal_sequence_urbg absl::random_internal_salted_seed_seq 
# absl::random_internal_iostream_state_saver absl::random_internal_generate_real 
# absl::random_internal_wide_multiply absl::random_internal_fastmath 
# absl::random_internal_nonsecure_base absl::random_internal_pcg_engine 
# absl::random_internal_randen_engine absl::random_internal_platform 
# absl::random_internal_randen absl::random_internal_randen_slow absl::random_internal_randen_hwaes 
# absl::random_internal_randen_hwaes_impl absl::random_internal_distribution_test_util 
# absl::random_internal_uniform_helper absl::status absl::statusor absl::string_view 
# absl::strings absl::charset absl::has_ostream_operator absl::strings_internal absl::str_format 
# absl::str_format_internal absl::pow10_helper absl::cord_internal absl::cordz_update_tracker 
# absl::cordz_functions absl::cordz_statistics absl::cordz_handle absl::cordz_info 
# absl::cordz_sample_token absl::cordz_update_scope absl::cord absl::cord_rep_test_util 
# absl::cord_test_helpers absl::cordz_test_helpers absl::graphcycles_internal 
# absl::kernel_timeout_internal absl::synchronization absl::thread_pool 
# absl::per_thread_sem_test_common absl::time absl::civil_time absl::time_zone 
# absl::time_internal_test_util absl::any absl::bad_any_cast absl::bad_any_cast_impl 
# absl::span absl::optional absl::bad_optional_access 
# absl::bad_variant_access absl::variant absl::compare absl::utility absl::if_constexpr
    message( STATUS "absl include path : ${absl_INCLUDE_DIRS}" )
    message( STATUS "absl libs: ${absl_LIBS}")
    
else()
    message( WARNING "absl package not found")
endif()


find_package(OpenCV CONFIG REQUIRED)
if (OpenCV_FOUND)
    message( STATUS "OpenCV found" )
    message( STATUS "OpenCV version : ${OpenCV_VERSION}" )
    message( STATUS "OpenCV directory path : ${OpenCV_DIR}" )
    message( STATUS "OpenCV include : ${OpenCV_INCLUDE_DIRS}" )
    message( STATUS "OpenCV libs : ${OpenCV_LIBS}" )
    include_directories(${OpenCV_INCLUDE_DIRS})
    file(GLOB OpenCV_DLLS "${OpenCV_DIR}/x64/vc16/bin/*.dll")
else()
    message( WARNING "OpenCV package not found")
endif()

find_package(Eigen3 3.4 REQUIRED NO_MODULE)
if (Eigen3_FOUND)
    message( STATUS "Eigen found")
    message( STATUS "Eigen version: ${Eigen3_VERSION}")
    message( STATUS "Eigen directory path: ${Eigen3_DIR}")
else()
    message( STATUS "Eigen package not found")
endif()


file(GLOB Proto_FILES "${CMAKE_SOURCE_DIR}/proto/*.proto")
add_library(Proto_OBJECTS OBJECT ${Proto_FILES})
target_link_libraries(Proto_OBJECTS PUBLIC protobuf::libprotobuf)
target_include_directories(Proto_OBJECTS PUBLIC "${CMAKE_SOURCE_DIR}/proto")

protobuf_generate(
    TARGET Proto_OBJECTS
    IMPORT_DIRS "${CMAKE_SOURCE_DIR}/proto"
    PROTOC_OUT_DIR ${CMAKE_SOURCE_DIR})

file(GLOB SRC_FILES "${CMAKE_SOURCE_DIR}/*.cc")
add_executable(${CMAKE_PROJECT_NAME} ${SRC_FILES})
set_property(TARGET ${CMAKE_PROJECT_NAME} PROPERTY CXX_STANDARD 17)

target_link_libraries(${CMAKE_PROJECT_NAME} ${absl_LIBS} ${OpenCV_LIBS} ${Protobuf_LIBRARIES})

add_custom_command(TARGET ${CMAKE_PROJECT_NAME}
                    POST_BUILD
                    COMMAND ${CMAKE_COMMAND} -E copy_if_different
                    ${OpenCV_DLLS}
                    $<TARGET_FILE_DIR:${CMAKE_PROJECT_NAME}>)

