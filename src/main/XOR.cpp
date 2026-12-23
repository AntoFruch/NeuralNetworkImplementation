#include <iostream>
#include <string>

#include "NeuralNetwork.h"
#include "NeuralNetworkBuilder.h"


std::string vectorToString(std::vector<float> v)
{
    std::string str{""};
    for (const auto& el : v)
    {
        str.append(std::format("{} ", el));
    }
    return str;
}

int main()
{
    srand(static_cast<unsigned int>(std::time(nullptr)));

    NeuralNetworkBuilder builder;
    NeuralNetwork network{builder.buildForTraining({2,2,1})};

    TrainingData data{
    {{0,0}, {0}},
    {{0,1}, {1}},
    {{1,0}, {1}},
    {{1,1}, {0}},
    };

    network.train(0.001f, data, 0.2f, 100);

    std::cout << network.to_string() << std::endl;
    for (const auto& [input, target] : data)
    {
        auto output = network.execute(input);
        std::cout
        << vectorToString(input) << "==> "
        << vectorToString(output) << "| "
        << "expected " << vectorToString(target)
        << "\n";
    }
}
