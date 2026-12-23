//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_NEURALNETWORK_H
#define FUZZY_SETS_SEM_PROJET_NEURALNETWORK_H
#include <vector>

#include "Layer.h"

using TrainingData = std::vector<std::pair<std::vector<float>, std::vector<float>>>;
class NeuralNetwork
{
    const std::size_t n_inputs;
    std::vector<std::unique_ptr<Layer>> mLayers;

public:
    explicit NeuralNetwork(std::size_t n_inputs);
    std::vector<float> execute(std::vector<float> inputs);
    void train(float epsilon, TrainingData data, float trainingRate, int successCondition,
               int maxIterations = 100000);

    std::string to_string();

    Layer* addLayer();

private:
    std::vector<float> forwardWalk(std::vector<float> inputs, ForwardWalkCache& cache);
};


#endif //FUZZY_SETS_SEM_PROJET_NEURALNETWORK_H
