if(WITH_AIX)
    target_sources(
        mlCouplingLib 
            PUBLIC 
                ${CMAKE_CURRENT_SOURCE_DIR}/aix/ml_coupling_maia_aix.cpp
    )
endif()

if(WITH_PHYDLL)
    target_sources(
        mlCouplingLib 
            PUBLIC 
                ${CMAKE_CURRENT_SOURCE_DIR}/phydll/ml_coupling_maia_phydll.cpp
    )
endif()

if(WITH_REFERENCE_MODEL)
    target_sources(
        mlCouplingLib 
            PUBLIC 
                ${CMAKE_CURRENT_SOURCE_DIR}/ref/ml_coupling_maia_ref.cpp
    )
endif()