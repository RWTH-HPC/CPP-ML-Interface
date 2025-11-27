#include "ml_coupling/openfoam/ml_coupling_openfoam.hpp"
#include "ml_coupling/openfoam/aix/ml_coupling_openfoam_aix.hpp"
#include "ml_coupling_strategy/aix/ml_coupling_strategy_aix.hpp"


MLCouplingOpenFOAMAix::MLCouplingOpenFOAMAix() = default;

MLCouplingOpenFOAMAix::~MLCouplingOpenFOAMAix() {
    finalize();
}

void MLCouplingOpenFOAMAix::init() {
    std::cout << "MLCouplingOpenFOAMAix::init()" << "\n";

    couplingStrategy = std::make_unique<MLCouplingStrategyAix<double, double>>();
    couplingStrategy->init();
}

void MLCouplingOpenFOAMAix::setup(
    Foam::dynamicFvMesh& mesh,
    Foam::wordList inputFieldIDs,
    Foam::wordList outputFieldIDs,
    std::string model_path
){
    std::cout << "MLCouplingOpenFOAMAix::setup()" << "\n"; 
    MLCouplingOpenFOAM::setup(mesh, inputFieldIDs, outputFieldIDs, model_path); // super constructor  

    input_fields_pre = new double[nTotalCells_ * nFieldsIn_]; // how to use template type parameters modelIn here?
    output_fields_post = new double[nTotalCells_ * nFieldsOut_]; // how to use template type parameters modelOut here?

    std::vector<int64_t> input_shape = {nTotalCells_, nFieldsIn_};
    std::vector<int64_t> output_shape = {nTotalCells_, nFieldsOut_};
    int batchSize = 10000;
    MPI_Comm app_comm = MPI_COMM_WORLD;
    bool enable_hybrid = false;
    float host_fraction = 0.0;

    couplingStrategy->setup(
        model_path,
        input_shape,
        input_fields_pre,
        output_shape,
        output_fields_post,
        batchSize,
        app_comm,
        enable_hybrid,
        host_fraction
    );
}

void MLCouplingOpenFOAMAix::preprocess_input(){
    std::cout << "MLCouplingOpenFOAMAix::preprocess_input()" << "\n";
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
}

void MLCouplingOpenFOAMAix::inference(){
    std::cout << "MLCouplingOpenFOAMAix::inference()" << "\n";

    couplingStrategy->inference();
}

void MLCouplingOpenFOAMAix::postprocess_output(){
    std::cout << "MLCouplingOpenFOAMAix::preprocess_output()" << "\n";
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
}

void MLCouplingOpenFOAMAix::finalize(){
    std::cout << "MLCouplingOpenFOAMAix::finalize()" << "\n";

    if(finalized) return;
    finalized = true;

    if (couplingStrategy) {
        couplingStrategy->finalize();
        couplingStrategy.reset();
    }

    // delete[] input_fields_pre;
    // delete[] output_fields_post;
}

