add_executable(hpt_replay_sender
  main.cpp
  synthetic_sensors.cpp
  fake_flight.cpp
  rocketpy_flight.cpp
  blueraven_flight.cpp)
target_link_libraries(hpt_replay_sender PRIVATE
  hpt_shared asio Threads::Threads nlohmann_json::nlohmann_json hpt_warnings)

# Default locations of the test data, so --data-dir / --trajectory are only
# needed to override them.
#   - Blue Raven logs live in ground_station/test_data/.
#   - The RocketPy trajectory is shared with the rest of the repo, so it lives in
#     the repo's tests/fixtures/trajectories/ (one level above ground_station/).
get_filename_component(HPT_REPO_ROOT "${PROJECT_SOURCE_DIR}/.." ABSOLUTE)
target_compile_definitions(hpt_replay_sender PRIVATE
  HPT_TEST_DATA_DIR="${PROJECT_SOURCE_DIR}/test_data"
  HPT_TRAJECTORY_FILE="${HPT_REPO_ROOT}/tests/fixtures/trajectories/escalante_spaceport_geodetic.json")
