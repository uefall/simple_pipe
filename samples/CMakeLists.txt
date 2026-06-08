add_executable(run_demo_cpp run_demo.cpp)
target_link_libraries(run_demo_cpp PRIVATE simple_pipe)
target_compile_definitions(run_demo_cpp PRIVATE SIMPLE_PIPE_SOURCE_DIR="${CMAKE_SOURCE_DIR}")

if(SIMPLE_PIPE_WITH_OPENCV)
  target_compile_definitions(run_demo_cpp PRIVATE SIMPLE_PIPE_WITH_OPENCV=1)
endif()
