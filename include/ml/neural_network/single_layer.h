//! @note Snyggt!
/**
 * @brief Simple neural network with one hidden and one output layer.
 */
#pragma once

#include <cstdint>
#include <vector>

#include "ml/neural_network/interface.h"
#include "ml/dense_layer/interface.h"

namespace ml::neural_network
{
/**
 * @brief A single-layer neural network (hidden + output).
 */
class SingleLayer final : public Interface
{
public:
    /**
     * @brief Create a new single-layer network.
     *
     * @param[in] hiddenLayer Reference to hidden dense layer.
     * @param[in] outputLayer Reference to output dense layer.
     * @param[in] trainInput  Reference to training input data.
     * @param[in] trainOutput Reference to training output data.
     */
    explicit SingleLayer(ml::dense_layer::Interface& hiddenLayer,
                         ml::dense_layer::Interface& outputLayer,
                         const std::vector<std::vector<double>>& trainInput,
                         const std::vector<std::vector<double>>& trainOutput) noexcept;

    ~SingleLayer() noexcept override = default;

    /**
     * @brief Predict output from input.
     */
    //! @note Denna metod bör kunna märkas noexcept; du omallokerar inte vektorer och kastar
    //!       inte undantag heller.
    const std::vector<double>& predict(const std::vector<double>& input) override;

    /**
     * @brief Train the network.
     *
     * @param epochCount   Number of epochs (>0)
     * @param learningRate Learning rate (>0)
     * @return True if training succeeded, false otherwise.
     */
    bool train(std::uint32_t epochCount, double learningRate = 0.01) noexcept;

    // Disable copy/move
    //! @note Snyggt!
    SingleLayer() = delete;
    SingleLayer(const SingleLayer&) = delete;
    SingleLayer(SingleLayer&&) = delete;
    SingleLayer& operator=(const SingleLayer&) = delete;
    SingleLayer& operator=(SingleLayer&&) = delete;

private:
    //! @note Medlemsvariablerna kan/bör dokumenteras.
    ml::dense_layer::Interface& myHiddenLayer;
    ml::dense_layer::Interface& myOutputLayer;
    const std::vector<std::vector<double>>& myTrainInput;
    const std::vector<std::vector<double>>& myTrainOutput;
    const std::uint32_t myTrainSetCount;
};
} // namespace ml::neural_network
