set(SIMPLE_PIPE_HEADERS
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/result.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/enums.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/log/logger.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/data/iconic_object.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/data/control_tuple.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/data/operator_io.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/media/frame_buffer.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/spec/graph_spec.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/spec/runtime_config.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/operator_descriptor.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/i_operator.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/stub_operator.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/operator_registry.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/preset/grab_image.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/preset/resize.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/operators/preset/collect_result.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/runtime/message_queue.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/runtime/stage.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/runtime/stage_graph.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/builder/pipeline_builder.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/pipeline/pipeline_result.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/pipeline/pipeline.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/pipeline/simple_pipeline.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/pipeline/pipeline_base.hpp
    ${CMAKE_SOURCE_DIR}/include/simple_pipe/util/test_image.hpp
)

set(SIMPLE_PIPE_SOURCES
    log/logger.cpp
    data/iconic_object.cpp
    data/control_tuple.cpp
    data/operator_io.cpp
    spec/graph_spec.cpp
    spec/runtime_config.cpp
    operators/stub_operator.cpp
    operators/registry.cpp
    operators/preset/grab_image.cpp
    operators/preset/resize.cpp
    operators/preset/collect_result.cpp
    runtime/message_queue.cpp
    runtime/stage.cpp
    runtime/stage_graph.cpp
    builder/pipeline_builder.cpp
    pipeline/pipeline.cpp
    util/test_image.cpp
)

add_library(simple_pipe STATIC ${SIMPLE_PIPE_SOURCES} ${SIMPLE_PIPE_HEADERS})
target_include_directories(simple_pipe
    PUBLIC
        ${CMAKE_SOURCE_DIR}/include
)
target_link_libraries(simple_pipe PUBLIC nlohmann_json::nlohmann_json)
target_compile_options(simple_pipe PRIVATE -Wall -Wextra -Wpedantic)

if(SIMPLE_PIPE_WITH_OPENCV)
  target_link_libraries(simple_pipe PUBLIC ${OpenCV_LIBS})
  target_include_directories(simple_pipe PUBLIC ${OpenCV_INCLUDE_DIRS})
  target_compile_definitions(simple_pipe PUBLIC SIMPLE_PIPE_WITH_OPENCV=1)
endif()

add_library(simple_pipe::simple_pipe ALIAS simple_pipe)
