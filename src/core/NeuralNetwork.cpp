//
// Created by Antonin Fruchet on 21/12/2026.
//

#include "NeuralNetwork.h"

#include <cassert>
#include <iostream>
#include <utility>


NeuralNetwork::NeuralNetwork(std::size_t n_inputs)
    : n_inputs(n_inputs)
{
}

std::vector<float> NeuralNetwork::execute(std::vector<float> inputs)
{
    assert(inputs.size() == n_inputs);
    auto& new_inputs{inputs};
    for (const auto& layer : mLayers)
    {
        new_inputs = layer->execute(new_inputs);
    }
    return new_inputs;
}


Layer* NeuralNetwork::addLayer()
{
    auto u_ptr = std::make_unique<Layer>();
    auto w_ptr = u_ptr.get();
    mLayers.push_back(std::move(u_ptr));
    return w_ptr;
}

std::string NeuralNetwork::to_string()
{
    std::string str{"NeuralNetwork{\n"};
    for (const auto& layer : mLayers)
    {
        str.append(layer->to_string());
    }
    str.append("}");
    return str;
}

std::vector<float> NeuralNetwork::forwardWalk(std::vector<float> inputs, ForwardWalkCache& cache)
{
    assert(inputs.size() == n_inputs);

    auto& new_inputs{inputs};
    for (const auto& layer : mLayers)
    {
        cache.layerInputs.push_back(new_inputs);
        new_inputs = layer->execute(new_inputs);
        cache.neuronOutputs.push_back(new_inputs);
    }
    return new_inputs;
}

void NeuralNetwork::train(float epsilon, TrainingData data, float trainingRate, int successCondition,
                          int maxIterations)
{
    if (data.empty()) return;

    int consecutiveSuccesses = 0;
    int iter = 0;
    while (consecutiveSuccesses < successCondition && iter < maxIterations)
    {
        ++iter;
        for (std::size_t sampleIdx = 0;
             sampleIdx < data.size() && consecutiveSuccesses < successCondition && iter < maxIterations;
             ++sampleIdx)
        {
            const auto& [input, target] = data[sampleIdx];

            ForwardWalkCache cache;
            auto result = this->forwardWalk(input, cache);
            const float mse = util::MSE(result, target);

            if (iter%10000 == 0)
            {
                std::cout << "[iter " << iter << "] sample=" << sampleIdx
                      << " in=(" << input[0] << "," << input[1] << ")"
                      << " target=" << target[0]
                      << " out=" << result[0]
                      << " mse=" << mse
                      << (mse < epsilon ? " [OK]" : " [UPD]") << '\n';
            }


            if (mse < epsilon)
            {
                consecutiveSuccesses++;
                continue;
            }

            consecutiveSuccesses = 0;
            std::vector<float> currentDelta;

            for (std::size_t i = mLayers.size(); i > 0; --i)
            {
                const std::size_t layerIdx = i - 1;
                auto const& layer = mLayers[layerIdx];
                auto& neurons = layer->getNeurons();
                const std::size_t n_neurons = neurons.size();
                const auto& layerInput = cache.layerInputs[layerIdx];

                std::vector prevDelta(layerInput.size(), 0.0f);

                const float mseScale = 2.0f / static_cast<float>(n_neurons);

                for (int j = 0; j < n_neurons; j++)
                {
                    const float output = cache.neuronOutputs[layerIdx][j];
                    const float dSig = output * (1.0f - output);

                    float delta;
                    if (layerIdx == mLayers.size() - 1)
                    {
                        const float err = target[j] - output;
                        delta = mseScale * err * dSig;
                    } else
                    {
                        delta = currentDelta[j] * dSig;
                    }
                    auto& neuron = neurons[j];
                    auto& weights = neuron->getWeights(); // adapte au nom réel de ton accesseur

                    for (std::size_t k = 0; k < layerInput.size(); ++k)
                    {
                        // 1. Propager vers la couche précédente avec l'ANCIEN poids
                        prevDelta[k] += weights[k] * delta;

                        // 2. Mettre à jour le poids
                        weights[k] += trainingRate * delta * layerInput[k];
                    }

                    // 3. Mettre à jour le biais/seuil (ou -= selon ta convention dans passForward)
                    neuron->getBias() -= trainingRate * delta;
                }

                currentDelta = std::move(prevDelta);
            }
        }
    }
}
