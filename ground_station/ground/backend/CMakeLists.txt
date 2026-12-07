# The backend's building blocks, as a library so tests can use them too.
add_library(hpt_ground_core STATIC
  json_encoder.cpp
  telemetry_pipeline.cpp
  udp_source.cpp)
target_include_directories(hpt_ground_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(hpt_ground_core
  PUBLIC hpt_shared crow nlohmann_json::nlohmann_json
  PRIVATE hpt_warnings)

add_executable(hpt_backend main.cpp)
target_link_libraries(hpt_backend PRIVATE hpt_ground_core hpt_warnings)

# Tell the program where the frontend files live so it can serve them.
target_compile_definitions(hpt_backend PRIVATE
  HPT_FRONTEND_DIR="${PROJECT_SOURCE_DIR}/ground/frontend")
