//
// Created by Antonin Fruchet on 21/12/2026.
//

#include "NeuralNetworkBuilder.h"

#include <format>
#include <stdexcept>

#include "pugixml.hpp"
#include "XMLParsingException.h"

NeuralNetwork NeuralNetworkBuilder::buildFromXML(std::string path)
{
    pugi::xml_document doc;
    if (auto result = doc.load_file(path.c_str()); !result)
    {
        throw XMLParsingException(std::format("Could not open scene because {}", result.description()));
    }

    auto network_node = doc.child("Network");
    if (network_node.empty())
    {
        throw XMLParsingException("Root node must be named \"Network\"");
    }

    NeuralNetwork network{network_node.attribute("n_inputs").as_uint()};
    std::size_t expectedWeights = network_node.attribute("n_inputs").as_uint();
    ActivationFunction activationFunc = util::activationFunctions
                                            .at(network_node
                                                .attribute("activation")
                                                .as_string()
                                                );

    for (const auto& layer_node : network_node.children("Layer"))
    {
        auto layer = network.addLayer();
        std::size_t neuronCount = 0;
        for (const auto& neuron_node : layer_node.children("Neuron"))
        {
            ++neuronCount;
            auto neuron = layer->addNeuron();
            neuron->setLabel(neuron_node.attribute("label").as_string());
            neuron->setActivationFunc(activationFunc);

            if (auto bias_attr = neuron_node.attribute("bias"); !bias_attr.empty())
                neuron->setBias(bias_attr.as_float());
            else
                neuron->setBias(0);

            std::vector<float> weights;
            for (const auto& weight_node : neuron_node.children("weight"))
            {
                if (auto value_attr = weight_node.attribute("value"); !value_attr.empty())
                    weights.push_back(value_attr.as_float());
                else
                    throw XMLParsingException("Every XML weight must have a value");
            }
            if (weights.size() != expectedWeights)
                throw XMLParsingException(std::format("Neuron '{}' has {} weights; expected {}",
                    neuron_node.attribute("label").as_string(), weights.size(), expectedWeights));
            neuron->setWeights(weights);
        }
        if (neuronCount == 0)
            throw XMLParsingException("Every XML layer must contain at least one neuron");
        expectedWeights = neuronCount;
    }
    return network;
}

NeuralNetwork NeuralNetworkBuilder::buildForTraining(std::initializer_list<std::size_t> layerSizes)
{
    if (layerSizes.size() < 2)
        throw std::invalid_argument("A network needs an input size and at least one layer size");

    auto size = layerSizes.begin();
    NeuralNetwork network{*size++};
    std::size_t previousSize = *layerSizes.begin();

    for (; size != layerSizes.end(); ++size)
    {
        Layer* layer = network.addLayer();
        for (std::size_t neuronIndex = 0; neuronIndex < *size; ++neuronIndex)
        {
            Neuron* neuron = layer->addNeuron();
            neuron->setLabel(std::format("layer neuron {}", neuronIndex));
            neuron->setActivationFunc(util::sigmoid);
            neuron->setBias(util::randomFloat());

            std::vector<float> weights(previousSize);
            for (float& weight : weights)
                weight = util::randomFloat();
            neuron->setWeights(weights);
        }
        previousSize = *size;
    }
    return network;
}
