//
// Created by Antonin Fruchet on 21/12/2026.
//

#include "Layer.h"

#include <iostream>

std::vector<float> Layer::execute(const std::vector<float>& inputs) const
{
    std::vector<float> result;
    result.reserve(mNeurons.size());

    for (const auto& n : mNeurons)
    {
        result.push_back(n->execute(inputs));
    }
    return result;
}

Neuron* Layer::addNeuron()
{
    auto u_ptr = std::make_unique<Neuron>();
    auto w_ptr = u_ptr.get();
    mNeurons.push_back(std::move(u_ptr));
    return w_ptr;
}

const std::vector<std::unique_ptr<Neuron>>& Layer::getNeurons()
{
    return mNeurons;
}

std::string Layer::to_string()
{
    std::string str{"Layer{\n"};
    for (const auto& neuron: mNeurons)
    {
        str.append(neuron->to_string());
    }
    return str.append("}");
}
