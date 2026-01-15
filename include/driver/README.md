# Raspberry Pi device drivers in C++
Drivrutiner för tryckknappar och lysdioder för Raspberry Pi.
## Exempelprogram

Följande exempelprogram demonstrerar användning av Raspberry Pi drivers eller stubbar, beroende på om flaggan `-DRPI` är definierad i makefilen enligt
instruktionerna i [root readme](../../README.md#kompilering-samt-körning-av-programmet).

```cpp
/**
 * @brief Example program demonstrating GPIO drivers.
 * 
 *        Raspberry Pi-specific drivers are used if the system if compiled for Raspberry Pi.
 *        Else driver stubs are used.
 */
#include <chrono>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <thread>

#ifdef RPI
#include "driver/button/rpi.h"
#include "driver/led/rpi.h"
#else
#include "driver/button/stub.h"
#include "driver/led/stub.h"
#endif

using namespace driver;

namespace
{
/** Mutex used to ensure that prints don't occur simultaneously. */
std::mutex mutex{};

/**
 * @brief Run the system.
 * 
 * @param[in] led LED to toggle.
 * @param[in] button Button to toggle the LED on rising edge.
 * @param[in] stop Flag indicating when to stop the system.
 */
void runSystem(led::Interface& led, button::Interface& button, bool& stop) noexcept
{
    constexpr auto risingEdge{button::Edge::Rising};

    {
        std::lock_guard<std::mutex> lock{mutex};
        std::cout << "Running the system!\n";
    }

    // Run the loop as long as the stop flag isn't set.
    while (!stop)
    {
        // Toggle the LED on rising edge event.
        if (button.hasEventOccurred(risingEdge)) 
        { 
            led.toggle(); 

            // Print the current state in the terminal.
            const char* state{led.isEnabled() ? "enabled" : "disabled"};
            {
                std::lock_guard<std::mutex> lock{mutex};
                std::cout << "LED " << state << "!\n";
            }
        }
    }
}

/**
 * @brief Stop the system on timeout.
 * 
 * @param[in] timeout_ms Timeout in milliseconds.
 * @param[in] stop Flag indicating when to stop the system.
 */
void stopSystem(const std::uint32_t timeout_ms, bool& stop) noexcept
{
    // Wait for timeout, then stop the system.
    stop = false;
    std::this_thread::sleep_for(std::chrono::milliseconds(timeout_ms));
    stop = true;
    
    {
        std::lock_guard<std::mutex> lock{mutex};
        std::cout << "Stopping the system!\n";
    }
}

#ifndef RPI
/**
 * @brief Simulate button events when using stubs.
 * 
 * @param[in] button Button stub to simulate inputs.
 * @param[in] eventInterval_ms Event interval sin milliseconds.
 * @param[in] stop Flag indicating when to stop the system.
 */
void simulateButtonEvents(button::Stub& button, const std::uint32_t eventInterval_ms,
                          bool& stop) noexcept
{
    bool input{false};

    // Run the simulation as long as the stop flag isn't set.
    while (!stop)
    {
        // Simulate a button input change every 'eventInterval_ms' milliseconds.
        std::this_thread::sleep_for(std::chrono::milliseconds(eventInterval_ms));
        input = !input;
        button.simulateInput(input);

        // Print the current state in the terminal.
        const char* state{button.isPressed() ? "pressed" : "released"};
        {
            std::lock_guard<std::mutex> lock{mutex};
            std::cout << "Button " << state << "!\n";
        }
    }
}
#endif
} // namespace

/**
 * @brief Toggle an LED connected to pin 17 at press of a button connected to pin 27.
 * 
 * @return 0 on success, -1 if initialization failed.
 */
int main()
{
    constexpr std::uint8_t ledPin{17U};
    constexpr std::uint8_t buttonPin{27U};

    // Initialize hardware - use stubs unless a Raspberry Pi is used.
    #ifdef RPI
        led::Rpi led{ledPin};
        button::Rpi button{buttonPin};
    #else
       led::Stub led{ledPin};
       button::Stub button{buttonPin};
    #endif

    // Return error code -1 if initilization failed.
    if (!led.isInitialized() || !button.isInitialized()) { return -1; }

    // Run the system, stop after 60 seconds.
    constexpr std::uint32_t timeout_ms{60000U};
    bool stopFlag{false};
    std::thread runThread{runSystem, std::ref(led), std::ref(button), std::ref(stopFlag)};
    std::thread stopThread{stopSystem, timeout_ms, std::ref(stopFlag)};

    // Simulate button events when using stubs.
    #ifndef RPI
    constexpr std::uint32_t buttonEventInterval_ms{1000U};
    std::thread buttonEventThread{
        simulateButtonEvents, std::ref(button), buttonEventInterval_ms, std::ref(stopFlag)};
    #endif

    // Synchronize the threads.
    runThread.join();
    stopThread.join();
    #ifndef RPI
        buttonEventThread.join();
    #endif

    // Return 0 to indicate success.
    return 0;
}
```