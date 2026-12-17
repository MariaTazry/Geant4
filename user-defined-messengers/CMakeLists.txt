cmake_minimum_required(VERSION 3.16)

project(Simulation)

find_package(Geant4 REQUIRED ui_all vis_all)

include(${Geant4_USE_FILE})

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

file(GLOB MACRO_FILES
    "${PROJECT_SOURCE_DIR}/*.mac"
)

foreach(MACRO_FILE ${MACRO_FILES})
    get_filename_component(
        MACRO_NAME ${MACRO_FILE} NAME
    )

    configure_file(
        ${MACRO_FILE}
        ${PROJECT_BINARY_DIR}/${MACRO_NAME}
        COPYONLY
    )
endforeach()