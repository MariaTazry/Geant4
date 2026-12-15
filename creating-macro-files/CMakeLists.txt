cmake_minimum_required(VERSION 3.16)

project(Simulation LANGUAGES CXX)

find_package(Geant4 REQUIRED ui_all vis_all)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(sim
    sim.cc
    construction.cc
    construction.hh
    physics.cc
    physics.hh
    action.cc
    action.hh
    generator.cc
    generator.hh
    detector.cc
    detector.hh
    run.cc
    run.hh
)

target_link_libraries(sim PRIVATE ${Geant4_LIBRARIES})

configure_file(vis.mac vis.mac COPYONLY)
configure_file(run.mac run.mac COPYONLY)