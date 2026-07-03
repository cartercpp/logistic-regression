//
// Created by cartercpp on 7/3/26.
//

#ifndef LOGISTICREGRESSION_LOGISTIC_REGRESSION_H
#define LOGISTICREGRESSION_LOGISTIC_REGRESSION_H

#include <stdexcept>
#include <array>
#include <vector>
#include <bitset>
#include <concepts>
#include <cstddef>
#include <cmath>

template <typename T>
concept Number = std::integral<T> || std::floating_point<T>;

template <std::size_t Dimension> requires (Dimension > 0)
class logistic_regression
{
public:

    // CONSTRUCTORS & STUFF

    logistic_regression(double min, double max, double learningRate, double bias = 0) noexcept
        : m_weights{}, m_min{min}, m_max{max}, m_learningRate{learningRate}, m_bias{bias}
    {}

    // METHODS

    template <Number ValueType>
    void fit(const std::array<ValueType, Dimension>& input, bool output)
    {
        const double prediction = Predict(input);
        const double error = prediction - output;

        for (std::size_t i = 0; i < Dimension; ++i)
            m_weights[i] -= m_learningRate * error * input[i] / m_max;

        m_bias -= m_learningRate * error;
    }

    template <Number ValueType, std::size_t Count>
    void fit(const std::vector<std::array<ValueType, Dimension>> inputs, const std::bitset<Count> outputs)
    {
        if (inputs.size() != Count)
            throw std::runtime_error{"The size of the inputs and outputs must be the same"};

        for (std::size_t i = 0; i < inputs.size(); ++i)
            fit(inputs[i], outputs[i]);
    }

    template <Number ValueType>
    bool classify(const std::array<ValueType, Dimension>& input) const
    {
        return Predict(input) > 0.5;
    }

private:

    template <Number ValueType>
    double Predict(const std::array<ValueType, Dimension>& input) const
    {
        double weightedSum = m_bias;
        for (std::size_t i = 0; i < Dimension; ++i)
            weightedSum += input[i] / m_max * m_weights[i];

        return Sigmoid(weightedSum);
    }

    static double Sigmoid(double x)
    {
        return 1 / (1 + std::exp(-x));
    }

    std::array<double, Dimension> m_weights;
    double m_min,
           m_max,
           m_learningRate,
           m_bias;
};

#endif //LOGISTICREGRESSION_LOGISTIC_REGRESSION_H