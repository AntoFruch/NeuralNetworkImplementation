//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_DEFS_H
#define FUZZY_SETS_SEM_PROJET_DEFS_H
#include <cassert>
#include <functional>
#include <map>
#include <random>
#include <cmath>

using ActivationFunction = std::function<float(float)>;
using ForwardWalkCache = struct
{
    // layerInputs[i] gives inputs fed to layer i (1st layer is 0)
    std::vector<std::vector<float>> layerInputs;
    // neuronOutput[i][j] gives output of neuron j of layer i
    std::vector<std::vector<float>> neuronOutputs;
};
namespace util {
    inline float randomFloat()
    {
        return (float)(rand()) / (float)(RAND_MAX)  - 0.5f;
    }

    // Activation functions
    inline float stepFunction(float x)
    {
        if (x>0)
            return 1.f;
        if (x==0)
            return 0.5f;
        return 0.f;
    }
    inline float sigmoid(float x)
    {
        if (x >= 0.0f)
        {
            const float e = std::exp(-x);
            return 1.0f / (1.0f + e);
        }
        const float e = std::exp(x);
        return e / (1.0f + e);
    }
    const inline std::map<std::string, ActivationFunction> activationFunctions{
        {"Step", stepFunction},
        {"Sigmoid", sigmoid},
    };

    // Autre
    inline float MSE(const std::vector<float>& a, const std::vector<float>& b)
    {
        assert(a.size() == b.size() && "MSE: vectors must have same size");
        assert(!a.empty() && "MSE: vectors must not be empty");

        float sum = 0.0f;
        for (std::size_t i = 0; i < a.size(); ++i)
        {
            const float diff = a[i] - b[i];
            sum += diff * diff;
        }

        return sum / static_cast<float>(a.size());
    }
}
#endif //FUZZY_SETS_SEM_PROJET_DEFS_H
