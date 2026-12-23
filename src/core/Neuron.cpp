//
// Created by Antonin Fruchet on 21/12/2026.
//

#include "Neuron.h"

#include <cassert>
#include <iostream>

float Neuron::execute(const std::vector<float>& inputs) const
{
    assert(inputs.size() == mWeights.size());
    float sum = 0;
    for (int i=0; i<inputs.size();++i)
    {
        sum+=inputs[i]*mWeights[i];
    }
    //std::cout << std::format("label: {}, result: {}", mLabel, mFunc(sum-mBias)) << std::endl;
    return mFunc(sum-mBias);
}

std::vector<float>& Neuron::getWeights()
{
    return mWeights;
}

void Neuron::setWeights(const std::vector<float>& weights)
{
    mWeights = weights;
}


float& Neuron::getBias()
{
    return mBias;
}

void Neuron::setBias(float bias)
{
    mBias = bias;
}

void Neuron::setActivationFunc(ActivationFunction func)
{
    mFunc = func;
}

void Neuron::setLabel(std::string label)
{
    mLabel = label;
}

std::string Neuron::to_string()
{
    std::string str{std::format("Neuron ({})", mLabel)};
    str.append("{\n");
    str.append(std::format("bias:{}\n", mBias));
    int i=0;
    for (const auto& w : mWeights)
    {
        str.append(std::format("w{}: {}\n", i++, w));
    }
    return str.append("}\n");
}
