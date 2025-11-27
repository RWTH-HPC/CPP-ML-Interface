#ifndef ML_COUPLING_OPENFOAM_AIX_HPP
#define ML_COUPLING_OPENFOAM_AIX_HPP

#include "ml_coupling/openfoam/ml_coupling_openfoam.hpp"
#include "ml_coupling_strategy/aix/ml_coupling_strategy_aix.hpp"

#include <iostream>
#include <memory>
#include <vector>

class MLCouplingOpenFOAMAix : public MLCouplingOpenFOAM<double*, double*>{
    public:
        MLCouplingOpenFOAMAix();
        virtual ~MLCouplingOpenFOAMAix();

        void init() override;

        void setup(
            Foam::dynamicFvMesh& mesh,
            Foam::wordList inputFieldIDs,
            Foam::wordList outputFieldIDs,
            std::string model_path
        );

        void finalize() override;

    protected:
        std::unique_ptr<MLCouplingStrategyAix<double, double>> couplingStrategy;

        void preprocess_input();
        void inference();
        void postprocess_output();

};




#endif // ML_COUPLING_OPENFOAM_AIX_HPP