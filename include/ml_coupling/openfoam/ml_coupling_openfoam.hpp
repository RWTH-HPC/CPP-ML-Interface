#ifndef ML_COUPLING_OPENFOAM_HPP
#define ML_COUPLING_OPENFOAM_HPP

#include "ml_coupling/ml_coupling.hpp"

#include <iostream>
#include <vector>

// OpenFOAM specific headers (tested with version 202412 (ESI))
#include "wordList.H"
#include "dynamicFvMesh.H"
#include "volFields.H" // /OpenFOAM-v2412/src/finiteVolume/fields/volFields/volFields.H

template <typename modelIn, typename modelOut>
class MLCouplingOpenFOAM : public MLCoupling<std::vector<Foam::volScalarField*>, std::vector<Foam::volScalarField*>>{
    public:
        MLCouplingOpenFOAM();
        virtual ~MLCouplingOpenFOAM();

        virtual void init() override = 0;

        virtual void setup(
            Foam::dynamicFvMesh& mesh,
            Foam::wordList inputFieldIDs,
            Foam::wordList outputFieldIDs,
            std::string model_path
        ){
            std::cout << "MLCouplingOpenFOAM::setup()" << "\n";

            nCells_ = mesh.nCells();

            const Foam::polyBoundaryMesh& bMesh = mesh.boundaryMesh();
            nPatches_ = bMesh.size();

            // calculate total number of cells, i.e. internal field + boundary cells
            nTotalCells_ = nCells_;
            int patchSize = 0;
            nFacesPerPatch_.clear();
            for (int i = 0; i < nPatches_; ++i)
            {
                if (Foam::isA<Foam::emptyPolyPatch>(bMesh[i]))
                {
                    patchSize = 0;
                }
                else
                {
                    patchSize = bMesh[i].size();
                }
                nTotalCells_ += patchSize;
                nFacesPerPatch_.push_back(patchSize);
            } 


            // create pointers to input fields
            input_fields.clear();
            forAll(inputFieldIDs, i)
            {
                Foam::word fieldName = inputFieldIDs[i];
                input_fields.push_back(mesh.getObjectPtr<Foam::volScalarField>(fieldName));
            }
            nFieldsIn_ = input_fields.size();


            // create pointers to output fields
            output_fields.clear();
            forAll(outputFieldIDs, i)
            {
                Foam::word fieldName = outputFieldIDs[i];
                output_fields.push_back(mesh.getObjectPtr<Foam::volScalarField>(fieldName));
            }
            nFieldsOut_ = output_fields.size();
        }

        void ml_step() override {
            std::cout << "MLCouplingOpenFOAM::ml_step()" << "\n";

            preprocess_input();
            inference();
            postprocess_output();
        }

        virtual void finalize() override = 0;

    protected:
        modelIn input_fields_pre;
        modelOut output_fields_post;

        int nFieldsIn_;
        int nFieldsOut_;
        int64_t nCells_;
        int64_t nPatches_;
        int64_t nTotalCells_;
        std::vector<int> nFacesPerPatch_ {}; //!< vector to keep track how many faces a patch has

        bool finalized = false;

        virtual void preprocess_input() = 0;
        virtual void inference() = 0;
        virtual void postprocess_output() = 0;

};

template <typename modelIn, typename modelOut>
inline MLCouplingOpenFOAM<modelIn, modelOut>::MLCouplingOpenFOAM() = default;

template <typename modelIn, typename modelOut>
inline MLCouplingOpenFOAM<modelIn, modelOut>::~MLCouplingOpenFOAM() {}



#endif // ML_COUPLING_OPENFOAM_HPP
