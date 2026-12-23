//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_NEURON_H
#define FUZZY_SETS_SEM_PROJET_NEURON_H
#include <vector>
#include "defs.h"

class Neuron
{
    std::string mLabel;

    std::vector<float> mWeights;
    float mBias{0};
    ActivationFunction mFunc{nullptr};

public:
    explicit Neuron()=default;
    [[nodiscard]] float execute(const std::vector<float>& inputs) const;


    void setLabel(std::string label);
    std::vector<float>& getWeights();
    void setWeights(const std::vector<float>& weights);
    float& getBias();
    void setBias(float bias);
    void setActivationFunc(ActivationFunction func);



    std::string to_string();
};




#endif //FUZZY_SETS_SEM_PROJET_NEURON_H
