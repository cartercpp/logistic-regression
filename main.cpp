#include <iostream>
#include <string>
#include <string_view>
#include <print>
#include <stdexcept>
#include <array>
#include <vector>
#include <random>
#include <ranges>
#include <algorithm>
#include "logistic_regression.h"

std::vector<std::string> Split(std::string_view, char);

int main()
{
    logistic_regression<3> whiteClassifier(0, 255, 0.005);

    std::random_device rd;
    std::uniform_int_distribution<int> dist(0, 255);

    for (int iter = 0; iter < 1'000'000; ++iter)
    {
        const std::array<int, 3> rgb{dist(rd), dist(rd), dist(rd)};
        const bool isWhite = (std::ranges::min(rgb) >= 240) && (std::ranges::max(rgb) - std::ranges::min(rgb) <= 10);
        whiteClassifier.fit(rgb, isWhite);
    }

    for (int iter = 0; iter < 10; ++iter)
        for (int red = 240; red <= 255; ++red)
            for (int green = 240; green <= 255; ++green)
                for (int blue = 240; blue <= 255; ++blue)
                {
                    const std::array<int, 3> rgb{red, green, blue};
                    const bool isWhite = (std::ranges::min(rgb) >= 240) && (std::ranges::max(rgb) - std::ranges::min(rgb) <= 10);
                    whiteClassifier.fit(rgb, isWhite);
                }

    while (true)
        try
        {
            std::string input;
            std::print("Input RGB: ");
            std::getline(std::cin, input);

            if (input.empty())
                break;
            else if ((input.front() != '(') || (input.back() != ')'))
                throw std::runtime_error{"Valid format: (R, G, B)"};

            input.erase(input.begin());
            input.pop_back();

            const auto splitInput = Split(input, ',');
            if (splitInput.size() != 3)
                throw std::runtime_error{"Valid format: (R, G, B)"};

            const int red = std::stoi(splitInput[0]),
                      green = std::stoi(splitInput[1]),
                      blue = std::stoi(splitInput[2]);

            const std::array<int, 3> rgb{red, green, blue};

            if (whiteClassifier.classify(rgb))
                std::println("({},{},{}) is white\n", red, green, blue);
            else
                std::println("({},{},{}) is not white\n", red, green, blue);
        }
        catch (const std::exception& e)
        {
            std::println("Error: {}\n", e.what());
        }
}