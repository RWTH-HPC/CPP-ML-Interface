#include "ml_coupling/openfoam/ml_coupling_openfoam.hpp"
#include "ml_coupling/openfoam/aix/ml_coupling_openfoam_aix.hpp"
#include "ml_coupling_strategy/aix/ml_coupling_strategy_aix.hpp"

#ifdef WITH_SCOREP
#include <scorep/SCOREP_User.h>
SCOREP_USER_REGION_DEFINE(initRegion);
SCOREP_USER_REGION_DEFINE(setupRegion);
SCOREP_USER_REGION_DEFINE(preprocessRegion);
SCOREP_USER_REGION_DEFINE(inferenceRegion);
SCOREP_USER_REGION_DEFINE(postprocessRegion);
SCOREP_USER_REGION_DEFINE(finalizeRegion);
#endif

MLCouplingOpenFOAMAix::MLCouplingOpenFOAMAix() = default;

MLCouplingOpenFOAMAix::~MLCouplingOpenFOAMAix() {
    finalize();
}

void MLCouplingOpenFOAMAix::init() {
    //std::cout << "MLCouplingOpenFOAMAix::init()" << "\n";
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(initRegion, "MLCouplingOpenFOAMAix::init", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    couplingStrategy = std::make_unique<MLCouplingStrategyAix<double, double>>();
    couplingStrategy->init();

    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(initRegion);
    #endif
}

void MLCouplingOpenFOAMAix::setup(
    Foam::dynamicFvMesh& mesh,
    Foam::wordList inputFieldIDs,
    Foam::wordList outputFieldIDs,
    std::string model_path,
    int param_Batchsize, // new param for Batchsize
    bool param_enable_hybrid,
    std::optional<float> param_host_fraction,
    bool enable_auto_hybrid,
    double initial_alpha
){
    //std::cout << "MLCouplingOpenFOAMAix::setup()" << "\n"; 
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(setupRegion, "MLCouplingOpenFOAMAix::setup", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    MLCouplingOpenFOAM::setup(mesh, inputFieldIDs, outputFieldIDs, model_path); // super constructor  

    input_fields_pre = new double[nTotalCells_ * nFieldsIn_]; // how to use template type parameters modelIn here?
    output_fields_post = new double[nTotalCells_ * nFieldsOut_]; // how to use template type parameters modelOut here?

    std::vector<int64_t> input_shape = {nTotalCells_, nFieldsIn_};
    std::vector<int64_t> output_shape = {nTotalCells_, nFieldsOut_};
    //int batchSize = 10000;
    MPI_Comm app_comm = MPI_COMM_WORLD;
    //bool enable_hybrid = false;
    //float host_fraction = 0.0;

    couplingStrategy->setup(
        model_path,
        input_shape,
        input_fields_pre,
        output_shape,
        output_fields_post,
        param_Batchsize, // replaced the initialized batchsize with the parameter from the constructor
        app_comm,
        param_enable_hybrid,
        param_host_fraction,
        enable_auto_hybrid, // <-- Nur der Variablenname!
        initial_alpha
    );

    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(setupRegion);
    #endif
}

void MLCouplingOpenFOAMAix::preprocess_input(){
    //std::cout << "MLCouplingOpenFOAMAix::preprocess_input()" << "\n";
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(preprocessRegion, "MLCouplingOpenFOAMAix::preprocess_input", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    // ( stored in ml_coupling_openfoam.hpp) input_fields_pre = input_fields (stored in ml_coupling.hpp)

    for (unsigned int j = 0; j < nFieldsIn_; ++j)
    {
        int offset = 0; // used to calculate offset from start of data ptr of tensor
        Foam::volScalarField& tmp = *input_fields[j];
        for (int i = 0; i < nCells_; ++i)
        {
            input_fields_pre[j + i * nFieldsIn_] = tmp[i];
        }
        offset += nCells_ * nFieldsIn_;
        for (int p = 0; p < nPatches_; ++p)
        {
            for (int i = 0; i < nFacesPerPatch_[p]; ++i)
            {
                input_fields_pre[offset + j + i * nFieldsIn_] = tmp.boundaryFieldRef()[p][i];
            }
            offset += nFacesPerPatch_[p] * nFieldsIn_;
        }
    }

    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(preprocessRegion);
    #endif
}

void MLCouplingOpenFOAMAix::inference(){
    //std::cout << "MLCouplingOpenFOAMAix::inference()" << "\n";
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(inferenceRegion, "MLCouplingOpenFOAMAix::inference", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    couplingStrategy->inference();

    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(inferenceRegion);
    #endif
}

void MLCouplingOpenFOAMAix::postprocess_output(){
    //std::cout << "MLCouplingOpenFOAMAix::postprocess_output()" << "\n";
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(postprocessRegion, "MLCouplingOpenFOAMAix::postprocess_output", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    // (stored in ml_coupling.hpp) output_fields = output_fields_post (stored in ml_coupling_openfoam.hpp)

    for (unsigned int j = 0; j < nFieldsOut_; ++j)
    {
        int offset = 0; // used to calculate offset from start of data ptr of tensor
        Foam::volScalarField& tmp = *output_fields[j];
        for (int i = 0; i < nCells_; ++i)
        {
            tmp[i] = output_fields_post[j + i * nFieldsOut_];
        }
        offset += nCells_ * nFieldsOut_;
        for (int p = 0; p < nPatches_; ++p)
        {
            for (int i = 0; i < nFacesPerPatch_[p]; ++i)
            {
                tmp.boundaryFieldRef()[p][i] = output_fields_post[offset + j + i * nFieldsOut_];
            }
            offset += nFacesPerPatch_[p] * nFieldsOut_;
        }
    }

    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(postprocessRegion);
    #endif
}

void MLCouplingOpenFOAMAix::finalize(){
    //std::cout << "MLCouplingOpenFOAMAix::finalize()" << "\n";
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_BEGIN(finalizeRegion, "MLCouplingOpenFOAMAix::finalize", SCOREP_USER_REGION_TYPE_FUNCTION);
    #endif

    if(finalized) return;
    finalized = true;

    if (couplingStrategy) {
        couplingStrategy->finalize();
        couplingStrategy.reset();
    }

    // delete[] input_fields_pre;
    // delete[] output_fields_post;
    
    #ifdef WITH_SCOREP
        SCOREP_USER_REGION_END(finalizeRegion);
    #endif
}

