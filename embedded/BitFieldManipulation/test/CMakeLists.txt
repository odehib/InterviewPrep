add_executable(BitFieldManipulationTests)
target_link_libraries(BitFieldManipulationTests BitFieldManipulation)

target_sources(BitFieldManipulationTests
  PUBLIC
    test.cpp
)

add_test(NAME BitFieldManipulationTests COMMAND BitFieldManipulationTests)

