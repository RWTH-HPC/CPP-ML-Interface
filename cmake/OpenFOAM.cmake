# adapted from reactivefoam_core (STFS@TUDarmstadt)

# the Basic configuration of OpenFOAM in CMake

# Check valid OpenFOAM is loaded
if(DEFINED ENV{WM_PROJECT_DIR})
	message(STATUS "OpenFOAM: " $ENV{WM_PROJECT_DIR})
else()
	message(FATAL_ERROR "The base OpenFOAM bashrc/module is not sourced")
endif(DEFINED ENV{WM_PROJECT_DIR})

set(OpenFOAM_VERSION $ENV{WM_PROJECT_VERSION}) 
set(OpenFOAM_DIR $ENV{WM_PROJECT_DIR})
set(OpenFOAM_LIB_DIR $ENV{FOAM_LIBBIN})
set(OpenFOAM_SRC $ENV{FOAM_SRC})
# set(SUNDIALS_ROOT $ENV{SUNDIALS_ROOT})
# set(CANTERA_ROOT $ENV{CANTERA_ROOT})
set(CORE_PROJECT_DIR $ENV{CORE_PROJECT_DIR})
# set(FLAMELET_CONFIG_DIR $ENV{FLAMELET_CONFIG_DIR})
set(FOAM_USER_APPBIN $ENV{FOAM_USER_APPBIN})
set(FOAM_USER_LIBBIN $ENV{FOAM_USER_LIBBIN})

# ====================== Some difference between ESI version and Foundation version ==================
# Of course you can change some parameters here, e.g., some pre-settings in ~/.OpenFOAM/prefs.h
# set(PATH_LIB_OPENMPI "openmpi-system")  # Foundation version

# access wmake cflags with "wmake -show-cxxflags"
add_compile_options(
    -DOPENFOAM=$ENV{FOAM_API}
    -pthread
    -DWM_ARCH_OPTION=64
    -DWM_DP
    -DWM_LABEL_SIZE=32
    -w
    -O3
    -DNoRepository
    -ftemplate-depth-100
    -fPIC
)

# Suppress all warnings for GCC and Clang
# option(SUPPRESS_WARNINGS "Suppress compiler warnings" ON)
# if (SUPPRESS_WARNINGS)
#     add_compile_options(
#         -Wall
#         -Wold-style-cast
#         -Wnon-virtual-dtor
#         -Wno-invalid-offsetof
#         -Wextra
#         -Wno-unused-parameter
#         -Wno-attributes
#         -Wno-unknown-pragmas)
# endif()

# =====================================================================================================
# Compiling configure
# add_definitions("${DEFINITIONS_COMPILE}")
# # ======== OS specific setting =============
# if(APPLE)
#     add_definitions(" -Ddarwin64 ")
# else()
#     add_definitions("-Dlinux64")
# endif(APPLE)

# ==========================================
# include base OpenFOAM and 3rd party include paths
include_directories(PUBLIC
    # ${CMAKE_CURRENT_SOURCE_DIR}/include
    # ${CMAKE_CURRENT_SOURCE_DIR}
    # Original OF include directories (alphabetical order)
    # some times it is required to give the path relative from FOAM_SRC since multiple files
    # have the same name and can only be distinguished based on there location
    ${OpenFOAM_SRC}/
    ${OpenFOAM_SRC}/combustionModels/lnInclude
    ${OpenFOAM_SRC}/dynamicFvMesh/lnInclude    
    ${OpenFOAM_SRC}/dynamicMesh/lnInclude
    ${OpenFOAM_SRC}/faOptions/lnInclude
    ${OpenFOAM_SRC}/fileFormats/lnInclude
    ${OpenFOAM_SRC}/finiteArea/lnInclude
    ${OpenFOAM_SRC}/finiteVolume/lnInclude
    ${OpenFOAM_SRC}/finiteVolume/
    ${OpenFOAM_SRC}/finiteVolume/cfdTools/
    ${OpenFOAM_SRC}/finiteVolume/cfdTools/incompressible/
    ${OpenFOAM_SRC}/lagrangian/basic/lnInclude
    ${OpenFOAM_SRC}/lagrangian/distributionModels/lnInclude
    ${OpenFOAM_SRC}/lagrangian/intermediate/lnInclude
    ${OpenFOAM_SRC}/lagrangian/turbulence/lnInclude
    ${OpenFOAM_SRC}/lagrangian/spray/lnInclude
    ${OpenFOAM_SRC}/meshTools/lnInclude
    ${OpenFOAM_SRC}/ODE/lnInclude
    ${OpenFOAM_SRC}/OpenFOAM/lnInclude  
    ${OpenFOAM_SRC}/OSspecific/POSIX/lnInclude 
    ${OpenFOAM_SRC}/parallel/distributed/lnInclude 
    ${OpenFOAM_SRC}/regionFaModels/lnInclude
    ${OpenFOAM_SRC}/regionModels/regionModel/lnInclude
    ${OpenFOAM_SRC}/regionModels/surfaceFilmModels/lnInclude
    ${OpenFOAM_SRC}/sampling/lnInclude
    ${OpenFOAM_SRC}/surfMesh/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/basic/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/chemistryModel/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/radiation/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/reactionThermo/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/SLGThermo/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/specie/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/thermophysicalFunctions/lnInclude
    ${OpenFOAM_SRC}/thermophysicalModels/thermophysicalProperties/lnInclude
    ${OpenFOAM_SRC}/transportModels
    ${OpenFOAM_SRC}/transportModels/compressible/lnInclude
    ${OpenFOAM_SRC}/triSurface/lnInclude
    ${OpenFOAM_SRC}/TurbulenceModels/turbulenceModels/lnInclude
    ${OpenFOAM_SRC}/TurbulenceModels/incompressible/lnInclude
    ${OpenFOAM_SRC}/TurbulenceModels/compressible/lnInclude
    ${OpenFOAM_SRC}/TurbulenceModels/turbulenceModels/lnInclude


    # Third-party include directories
    # ${CANTERA_ROOT}/include
    # ${SUNDIALS_ROOT}/include
    # ${FLAMELET_CONFIG_DIR}/include
)

# not required for now
set(HEADERS_FOAM 

)

link_directories(
    # FOAM libraries
    ${OpenFOAM_LIB_DIR} 
    ${OpenFOAM_LIB_DIR}/dummy 
    # ${OpenFOAM_LIB_DIR}/${PATH_LIB_OPENMPI}

    # FOAM User libraries
    ${FOAM_USER_LIBBIN}
    
    # Third-party libraries
    # ${SUNDIALS_ROOT}/lib64
    # ${CANTERA_ROOT}/lib
    # ${FLAMELET_CONFIG_DIR}/lib
)
