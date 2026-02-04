/**
 * @brief Neural network implementation with dense layers.
 */
#include <iomanip>
#include <iostream>
#include <vector>
#include <cstdint>
#include <string>
#include <sstream>
#include <random>
#include <cctype>

#include "ml/dense_layer/dense_layer.h"
#include "ml/neural_network/single_layer.h"

#if defined(RPI)
    #include "driver/button/rpi.h"
    #include "driver/led/rpi.h"
#else
    #include "driver/button/stub.h"
    #include "driver/led/stub.h"
#endif

namespace
{
/**
 * @brief Print numbers held by the given vector.
 *
 * @param[in] numbers Vector holding the numbers to print.
 * @param[in] ostream Output stream to use (default = terminal print).
 */
void printNumbers(const std::vector<double>& numbers, std::ostream& ostream = std::cout)
{
    if (numbers.empty()) { return; }

    const auto end{&numbers[numbers.size() - 1U]};

    for (const auto& number : numbers)
    {
        ostream << number;
        if (end != &number) { ostream << " "; }
    }
}

/**
 * @brief Perform prediction with the given neural network, 1 decimal precision.
 *
 * @param[in] network Neural network to predict with.
 * @param[in] inputData Input data to predict with.
 * @param[in] ostream Output stream to use (default = terminal print).
 */
void predict(ml::neural_network::Interface& network,
             const std::vector<std::vector<double>>& inputData,
             std::ostream& ostream = std::cout)
{
    ostream << std::fixed << std::setprecision(1);

    if (inputData.empty())
    {
        ostream << "No input data!\n";
        return;
    }

    ostream << "--------------------------------------------------------------------------------\n";
    for (const auto& input : inputData)
    {
        const auto prediction{network.predict(input)};
        ostream << "Input: ";
        printNumbers(input, ostream);
        ostream << ", predicted output: ";
        printNumbers(prediction, ostream);
        ostream << "\n";
    }
    ostream << "--------------------------------------------------------------------------------\n\n";
}

/**
 * @brief Parse a user-provided 4-bit input.
 *
 * Accepts either:
 *   - "0101" (exactly 4 chars)
 *   - "0 1 0 1" (4 integers)
 *
 * @return true if parsed successfully, false otherwise.
 */
//!  @bite Snyggt jobbat med denna funktion!
bool parse4BitInput(const std::string& line, std::vector<double>& out)
{
    out.clear();

    // Remove whitespace copy for compact formats.
    std::string compact;
    compact.reserve(line.size());
    for (const char c : line)
    {
        if (!std::isspace(static_cast<unsigned char>(c))) { compact.push_back(c); }
    }

    // Format 1: "0101"
    if (compact.size() == 4U)
    {
        for (const char c : compact)
        {
            if (c != '0' && c != '1') { return false; }
            out.push_back(static_cast<double>(c - '0'));
        }
        return true;
    }

    // Format 2: "0 1 0 1"
    std::istringstream iss(line);
    int v{};
    while (iss >> v)
    {
        if (v != 0 && v != 1) { return false; }
        out.push_back(static_cast<double>(v));
    }

    return out.size() == 4U;
}

/**
 * @brief Run a terminal-based simulation that feeds inputs to the network.
 */
//! @note Kul att se att du stödjer tillägg av command line argument för att styra exekveringen.
int runSimulation(ml::neural_network::Interface& network, int argc, char** argv)
{
    // Defaults.
    bool interactive{true};
    std::size_t randomSteps{0U};
    std::uint64_t seed{12345U};

    for (int i{1}; i < argc; ++i)
    {
        const std::string a{argv[i]};

        if (a == "--help" || a == "-h")
        {
            std::cout
                << "Simulation options:\n"
                << "  --interactive              Read inputs from terminal (default)\n"
                << "  --random N                 Run N random 4-bit inputs\n"
                << "  --seed S                   RNG seed for --random (default 12345)\n\n"
                << "Input formats (interactive):\n"
                << "  0101\n"
                << "  0 1 0 1\n"
                << "Type 'q' to quit.\n";
            return 0;
        }

        if (a == "--interactive")
        {
            interactive = true;
            continue;
        }

        if (a == "--random")
        {
            if (i + 1 >= argc)
            {
                std::cerr << "Missing value for --random\n";
                return -1;
            }
            interactive = false;
            randomSteps = static_cast<std::size_t>(std::stoul(argv[++i]));
            continue;
        }

        if (a == "--seed")
        {
            if (i + 1 >= argc)
            {
                std::cerr << "Missing value for --seed\n";
                return -1;
            }
            seed = static_cast<std::uint64_t>(std::stoull(argv[++i]));
            continue;
        }
    }

    // Use stubs in simulation builds. On RPi you can still run --simulate, but we don't touch GPIO.
    using ledDriver = driver::led::Stub;
    ledDriver led{0U};
    bool prevState{false};

    //! @note Oj, du kör med ett lambda, coolt! Detta passar utmärkt i detta fall, då kodsegmentet 
    //!       bara används lokalt i funktionen. Jag kör oftast med rena funktioner, då jag tycker 
    //!       att det ofast blir tydligare, men i fall som detta tycker att ett lambda passar bra.
    auto handleInput = [&](const std::vector<double>& input)
    {
        const std::vector<double> output{network.predict(input)};
        const bool state{output[0] >= 0.5};
        led.write(state);

        std::cout << "Input: ";
        printNumbers(input);
        std::cout << "\tPrediction: " << std::fixed << std::setprecision(3) << output[0];
        std::cout << "\tLED: " << (state ? "ON" : "OFF") << "\n";

        if (state != prevState)
        {
            std::cout << (state ? ".~~* LED\tON *~~." : "*:.. LED\tOFF ..:*") << "\n\n";
            prevState = state;
        }
    };

    if (!interactive)
    {
        std::mt19937_64 rng(seed);
        std::bernoulli_distribution bit(0.5);

        for (std::size_t i{}; i < randomSteps; ++i)
        {
            std::vector<double> input{static_cast<double>(bit(rng)),
                                     static_cast<double>(bit(rng)),
                                     static_cast<double>(bit(rng)),
                                     static_cast<double>(bit(rng))};
            handleInput(input);
        }
        return 0;
    }

    std::cout << "Interactive simulation. Enter 4-bit inputs (e.g. 0101 or 0 1 0 1). Type 'q' to quit.\n";
    std::string line;
    while (true)
    {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) { break; }
        if (line == "q" || line == "quit" || line == "exit") { break; }

        std::vector<double> input;
        if (!parse4BitInput(line, input))
        {
            std::cout << "Invalid input. Use 0101 or 0 1 0 1\n";
            continue;
        }

        handleInput(input);
    }

    return 0;
}
} // namespace

/**
 * @brief Train and predict with a simple neural network.
 *
 * @return 0 on success, or -1 on failure.
 */
int main(int argc, char** argv)
{
    // =========================
    // GPIO PINS (used only on Raspberry Pi builds)
    // =========================
    //! \note Snyggt sätt att komma runt kompileringsvarningar om "unused variables", vilket leder 
    //        till kompileringsfel i detta bygge (tack vare -Wall samt -Werror i makefilen).
    [[maybe_unused]] constexpr std::uint8_t ledPin{24U};
    [[maybe_unused]] constexpr std::uint8_t buttonPin0{17U};
    [[maybe_unused]] constexpr std::uint8_t buttonPin1{27U};
    [[maybe_unused]] constexpr std::uint8_t buttonPin2{22U};
    [[maybe_unused]] constexpr std::uint8_t buttonPin3{23U};

    // Implement the total number of buttons.
    [[maybe_unused]] constexpr std::size_t buttonCount{4U};

    // Neural network parameters.
    constexpr std::size_t inputCount{4U};
    constexpr std::size_t hiddenCount{5U};
    constexpr std::size_t outputCount{1U};

    // Training parameters.
    constexpr std::size_t epochCount{20000};
    constexpr double learningRate{0.01};
    constexpr double targetPrecision{0.99};

    // Training data: 4-bit parity (odd number of ones => 1, else 0).
    const std::vector<std::vector<double>> trainInput{
        {0,0,0,0}, {0,0,0,1}, {0,0,1,0}, {0,0,1,1},
        {0,1,0,0}, {0,1,0,1}, {0,1,1,0}, {0,1,1,1},
        {1,0,0,0}, {1,0,0,1}, {1,0,1,0}, {1,0,1,1},
        {1,1,0,0}, {1,1,0,1}, {1,1,1,0}, {1,1,1,1}
    };

    const std::vector<std::vector<double>> trainOutput{
        {0}, {1}, {1}, {0},
        {1}, {0}, {0}, {1},
        {1}, {0}, {0}, {1},
        {0}, {1}, {1}, {0}
    };

    // Create the dense layers.
    ml::dense_layer::DenseLayer hiddenLayer{hiddenCount, inputCount, ml::ActFunc::Tanh};
    ml::dense_layer::DenseLayer outputLayer{outputCount, hiddenCount};

    // Create a single-layer neural network.
    ml::neural_network::SingleLayer network{hiddenLayer, outputLayer, trainInput, trainOutput};

    // Detect simulation mode via CLI.
    // In non-RPI builds, we default to simulation unless explicitly compiled for RPi.
    bool simulate{false};
    for (int i{1}; i < argc; ++i)
    {
        const std::string a{argv[i]};
        if (a == "--simulate" || a == "--sim") { simulate = true; }
    }

#if !defined(RPI)
    // On non-RPi builds we always simulate (no GPIO).
    simulate = true;
#endif

    // Train until reaching target precision (or failure).
    while (true)
    {
        constexpr double error{-1.0};
        const auto precision{network.train(epochCount, learningRate)};

        if (error == precision)
        {
            std::cout << "Training failed!\n";
            return -1;
        }

        std::cout << "Precision: " << std::fixed << std::setprecision(2) << precision << "\n";
        if (targetPrecision <= precision) { break; }
    }

    // Optional: show predictions for the full truth table once after training.
    predict(network, trainInput);

    if (simulate)
    {
        // Run a terminal simulation (no GPIO).
        return runSimulation(network, argc, argv);
    }

//! Snygg hantering vid bygge för RPi samt vid användning av stubbar när hårdvara saknas.
#if defined(RPI)
    // Aliases for LED and button drivers.
    using ledDriver = driver::led::Rpi;
    using buttonDriver = driver::button::Rpi;

    // Create LED and buttons.
    ledDriver led{ledPin};
    buttonDriver button0{buttonPin0};
    buttonDriver button1{buttonPin1};
    buttonDriver button2{buttonPin2};
    buttonDriver button3{buttonPin3};

    const std::vector<driver::button::Interface*> buttons{&button0, &button1, &button2, &button3};

    bool prevState{false};

    // Vector holding button inputs.
    std::vector<double> buttonInputs(buttons.size());

    // Continuous loop - check the buttons, control the LED accordingly.
    while (true)
    {
        const bool eventOccured{
            button0.hasEventOccurred(driver::button::Edge::Both) ||
            button1.hasEventOccurred(driver::button::Edge::Both) ||
            button2.hasEventOccurred(driver::button::Edge::Both) ||
            button3.hasEventOccurred(driver::button::Edge::Both)
        };

        if (!eventOccured) { continue; }

        // Convert button states to floating-point numbers to feed it to the neural network.
        for (std::size_t i{}; i < buttonCount; ++i)
        {
            buttonInputs[i] = buttons[i]->isPressed() ? 0.0 : 1.0;
        }

        const std::vector<double> output{network.predict(buttonInputs)};
        const bool state{output[0] >= 0.5};

        led.write(state);

        if (state != prevState)
        {
            std::cout << "Button inputs:\n";
            printNumbers(buttonInputs);
            std::cout << "\n\nResult: ";
            std::cout << (state ? ".~~* LED\tON *~~." : "*:.. LED\tOFF ..:*") << "\n\n";
            prevState = state;
        }
    }

#else
    // This should not happen, but keeps the compiler happy if simulate is forced off.
    std::cout << "Built without RPI support. Rebuild with 'make rpi' on Raspberry Pi.\n";
#endif

    return 0;
}
