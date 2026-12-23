#include <algorithm>
#include <iomanip>
#include <iterator>
#include <filesystem>
#include <iostream>
#include <limits>
#include <utility>
#include <stdexcept>
#include <string>
#include <vector>

#include "ImageToPixels.h"
#include "NeuralNetwork.h"
#include "NeuralNetworkBuilder.h"
#include "pugixml.hpp"

struct DigitData
{
    TrainingData training;
    TrainingData testing;
};

namespace
{
    std::vector<float> makeDigitTarget(int digit)
    {
        std::vector<float> target(10, 0.0f);
        target[static_cast<std::size_t>(digit)] = 1.0f;
        return target;
    }
}

int predictedDigit(const std::vector<float>& outputs)
{
    return static_cast<int>(std::distance(outputs.begin(),
        std::max_element(outputs.begin(), outputs.end())));
}

DigitData loadDigitData(const std::string& directory)
{
    const std::filesystem::path root(directory);
    DigitData data;
    pugi::xml_document document;
    const auto manifestPath = root / "dataset.xml";
    const auto loaded = document.load_file(manifestPath.c_str());
    if (!loaded)
        throw std::runtime_error("Could not load dataset manifest: " + std::string(loaded.description()));
    const auto dataset = document.child("Dataset");
    if (!dataset)
        throw std::runtime_error("Dataset manifest must have a <Dataset> root");

    for (const auto& imageNode : dataset.children("Image"))
    {
        const std::string filename = imageNode.attribute("file").as_string();
        const int digit = imageNode.attribute("class").as_int(-1);
        const std::string split = imageNode.attribute("split").as_string();
        if (filename.empty() || digit < 0 || digit > 9)
            throw std::runtime_error("Each <Image> needs a file and a class from 0 to 9");
        TrainingData* destination = split == "training" ? &data.training :
                                    split == "testing" ? &data.testing : nullptr;
        if (destination == nullptr)
            throw std::runtime_error("Image split must be 'training' or 'testing': " + filename);

        const auto pixels = ImageToPixels::load((root / filename).string());
        if (pixels.size() != 28 * 28)
            throw std::runtime_error("Expected a 28x28 image: " + filename);
        std::vector<float> input;
        input.reserve(pixels.size());
        for (const int pixel : pixels)
            input.push_back(static_cast<float>(pixel));
        destination->push_back({std::move(input), makeDigitTarget(digit)});
    }
    if (data.training.empty() || data.testing.empty())
        throw std::runtime_error("Dataset manifest must contain training and testing images");
    return data;
}

int main()
{
    srand(static_cast<unsigned int>(std::time(nullptr)));
    try
    {
        const DigitData data = loadDigitData("resources/28x28-digits");
        std::cout << "Loaded " << data.training.size() << " training images and "
                  << data.testing.size() << " testing images.\n";
        std::cout << "Each input has " << data.training.front().first.size() << " pixels; "
                  << "each target has " << data.training.front().second.size() << " classes.\n";

        NeuralNetworkBuilder builder;
        auto network = builder.buildForTraining({784, 64, 10});
        std::cout << "Training network 784-64-10...\n";
        network.train(0.01f, data.training, 0.03f, 100, 500000);

        struct ClassResults
        {
            std::size_t correct = 0;
            std::size_t total = 0;
            std::vector<std::string> logs;
        };
        std::vector<ClassResults> results(10);
        for (const auto& [input, target] : data.testing)
        {
            const int expected = predictedDigit(target);
            const auto outputs = network.execute(input);
            const int prediction = predictedDigit(outputs);
            const bool accurate = prediction == expected;
            auto& classResults = results[static_cast<std::size_t>(expected)];
            ++classResults.total;
            classResults.correct += accurate ? 1 : 0;
            std::string log = "expected " + std::to_string(expected) + ", outputs [";
            for (std::size_t i = 0; i < outputs.size(); ++i)
                log += (i == 0 ? "" : ", ") + std::to_string(outputs[i]);
            log += "], predicted " + std::to_string(prediction) +
                   (accurate ? " -> OK" : " -> Fail");
            classResults.logs.push_back(std::move(log));
        }
        std::size_t correct = 0;
        std::size_t total = 0;
        std::cout << "\nTesting by class:\n";
        for (std::size_t digit = 0; digit < results.size(); ++digit)
        {
            const auto& classResults = results[digit];
            if (classResults.total == 0)
                continue;
            const double classAccuracy = 100.0 * classResults.correct / classResults.total;
            std::cout << "\nClass " << digit << " (" << classResults.correct << "/"
                      << classResults.total << ", " << std::fixed << std::setprecision(2)
                      << classAccuracy << "%):\n";
            for (const auto& log : classResults.logs)
                std::cout << log << '\n';
            correct += classResults.correct;
            total += classResults.total;
        }
        const double accuracy = total == 0 ? 0.0 : 100.0 * correct / total;
        std::cout << "\nAccuracy: " << correct << "/" << total << " ("
                  << std::fixed << std::setprecision(2) << accuracy << "%)\n";
    }
    catch (const std::exception& error)
    {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
