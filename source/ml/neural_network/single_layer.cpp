//! @note Bra jobbat även här!
/**
 * @brief Implementation of SingleLayer neural network.
 */
#include "ml/neural_network/single_layer.h"

//! @note Placera standardheaders ovanför lokala headers.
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

//! @note Som jag skrev i headerfilen bör denna metod markeras noexcept.
const std::vector<double>& SingleLayer::predict(const std::vector<double>& input)
{
    // Feed forward through hidden → output layers
    myHiddenLayer.feedforward(input);
    myOutputLayer.feedforward(myHiddenLayer.output());
    return myOutputLayer.output();
}

bool SingleLayer::train(std::uint32_t epochCount, double learningRate) noexcept
{
    //! @note Placera helst parenteser runt villkoren. Dels tydliggör du din avsikt, dels slipper
    //!       du varningar om att du förlitar dig på "operator precedence", dvs. du förlitar dig på
    //!       att operator == går för ||. Detta stämmer ju, så det fungerar, men om du analyserar
    //!       din kod med ett statiskt analysverktyg hade du förmodligen fått en varning om detta.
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
