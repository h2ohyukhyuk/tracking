# Generated sources and upstream-compatible include paths stay in the build tree.
set(gen "${CMAKE_CURRENT_BINARY_DIR}/generated")
file(MAKE_DIRECTORY "${gen}/mediapipe/util/tracking")
set(proto_sources)
set(proto_headers)
set(proto_inputs)
set(proto_names motion_models region_flow camera_motion flow_packager tracking)

foreach(name IN LISTS proto_names)
  list(APPEND proto_inputs "${CMAKE_CURRENT_SOURCE_DIR}/proto/${name}.proto")
  list(APPEND proto_sources "${gen}/${name}.pb.cc")
  list(APPEND proto_headers "${gen}/${name}.pb.h")
  file(GENERATE OUTPUT "${gen}/mediapipe/util/tracking/${name}.pb.h"
    CONTENT "#pragma once\n#include \"${gen}/${name}.pb.h\"\n")
endforeach()

add_custom_command(OUTPUT ${proto_sources} ${proto_headers}
  COMMAND protobuf::protoc --cpp_out=${gen} --proto_path=${CMAKE_CURRENT_SOURCE_DIR}/proto ${proto_inputs}
  DEPENDS protobuf::protoc ${proto_inputs} VERBATIM)
add_library(tracking_proto STATIC ${proto_sources} ${proto_headers})
target_link_libraries(tracking_proto PUBLIC protobuf::libprotobuf)
target_include_directories(tracking_proto PUBLIC "${gen}")
