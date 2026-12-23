//
// Created by Antonin Fruchet on 21/12/2026.
//

#ifndef FUZZY_SETS_SEM_PROJET_LAYER_H
#define FUZZY_SETS_SEM_PROJET_LAYER_H
#include <vector>

#include "Neuron.h"


class Layer
{
    std::vector<std::unique_ptr<Neuron>> mNeurons;

public:
    explicit Layer()=default;
    [[nodiscard]] std::vector<float> execute(const std::vector<float>& inputs) const;
    Neuron* addNeuron();

    const std::vector<std::unique_ptr<Neuron>>& getNeurons();

    std::string to_string();
};


#endif //FUZZY_SETS_SEM_PROJET_LAYER_H
