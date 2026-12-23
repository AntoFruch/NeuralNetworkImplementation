//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_NEURALNETWORKBUILDER_H
#define FUZZY_SETS_SEM_PROJET_NEURALNETWORKBUILDER_H
#include <initializer_list>
#include <string>
#include "NeuralNetwork.h"

class NeuralNetworkBuilder
{
public:
    NeuralNetwork buildFromXML(std::string path);

    // Sizes contain the input count followed by each layer's neuron count.
    // Example: {2, 2, 1} creates a 2-2-1 network for training.
    NeuralNetwork buildForTraining(std::initializer_list<std::size_t> layerSizes);
};


#endif //FUZZY_SETS_SEM_PROJET_NEURALNETWORKBUILDER_H
