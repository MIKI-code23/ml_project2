/**
 * @file interface.h
 * @brief Neural network interface.
 */
#pragma once

#include <vector>

namespace ml::neural_network
{
/**
 * @brief Base interface for a neural network.
 */
class Interface
{
public:
    /**
     * @brief Virtual destructor for safe polymorphic destruction.
     */
    virtual ~Interface() noexcept = default;

    /**
     * @brief Perform prediction using the neural network.
     * 
     * @param[in] input Input vector.
     * @return Reference to output vector.
     */
    virtual const std::vector<double>& predict(const std::vector<double>& input) = 0;
};
} // namespace ml::neural_network
