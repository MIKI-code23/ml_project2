/**
 * @file single_layer.cpp
 * @brief Implementation of SingleLayer neural network.
 */
#include "ml/neural_network/single_layer.h"

#include <algorithm>

namespace ml::neural_network
{
SingleLayer::SingleLayer(ml::dense_layer::Interface& hiddenLayer,
                         ml::dense_layer::Interface& outputLayer,
                         const std::vector<std::vector<double>>& trainInput,
                         const std::vector<std::vector<double>>& trainOutput) noexcept
    : myHiddenLayer{hiddenLayer},
      myOutputLayer{outputLayer},
      myTrainInput{trainInput},
      myTrainOutput{trainOutput},
      myTrainSetCount{static_cast<std::uint32_t>(
          std::min(trainInput.size(), trainOutput.size()))}
{
}

const std::vector<double>& SingleLayer::predict(const std::vector<double>& input)
{
    // Feed forward through hidden → output layers
    myHiddenLayer.feedforward(input);
    myOutputLayer.feedforward(myHiddenLayer.output());
    return myOutputLayer.output();
}

bool SingleLayer::train(std::uint32_t epochCount, double learningRate) noexcept
{
    if (myTrainSetCount == 0U || epochCount == 0U || learningRate <= 0.0)
    {
        return false;
    }

    // Initialize all trainable parameters with values in the range [0.0, 1.0].
    myHiddenLayer.reinitParams();
    myOutputLayer.reinitParams();

    for (std::uint32_t epoch = 0; epoch < epochCount; ++epoch)
    {
        for (std::uint32_t i = 0; i < myTrainSetCount; ++i)
        {
            const auto& input = myTrainInput[i];
            const auto& ref   = myTrainOutput[i];

            // 1. Forward pass
            myHiddenLayer.feedforward(input);
            myOutputLayer.feedforward(myHiddenLayer.output());

            // 2. Backpropagation
            myOutputLayer.backpropagate(ref);
            myHiddenLayer.backpropagate(myOutputLayer);

            // 3. Optimization
            myOutputLayer.optimize(myHiddenLayer.output(), learningRate);
            myHiddenLayer.optimize(input, learningRate);
        }
    }
    return true;
}
} // namespace ml::neural_network
