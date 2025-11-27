if(WITH_AIX)
    target_sources(
        mlCouplingLib 
            PUBLIC 
                ${CMAKE_CURRENT_SOURCE_DIR}/aix/ml_coupling_openfoam_aix.cpp
    )
endif()