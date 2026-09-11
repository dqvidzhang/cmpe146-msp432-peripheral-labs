#include <ti/devices/msp432p4xx/driverlib/driverlib.h>

#include <cstdint>

#include "../hal/gpio.hpp"


class msp432_output_pin : public lab1::output_pin
{
public:
  msp432_output_pin(std::uint8_t p_pin)
      : m_pin(p_pin)
  {
  }

private:
  bool driver_configure(settings const& p_settings) override
  {
    // We are not using the settings yet
    (void)p_settings;

    // Create a mask for the pin
    std::uint8_t mask =
        static_cast<std::uint8_t>(1U << m_pin);

    // Select normal GPIO mode
    P2->SEL0 &= static_cast<std::uint8_t>(~mask);
    P2->SEL1 &= static_cast<std::uint8_t>(~mask);

    // Configure pin as output
    P2->DIR |= mask;

    return true;
  }

  void driver_level(bool p_high) override
  {
    std::uint8_t mask =
        static_cast<std::uint8_t>(1U << m_pin);

    if (p_high) {
      // Set pin HIGH
      P2->OUT |= mask;
    } else {
      // Set pin LOW
      P2->OUT &= static_cast<std::uint8_t>(~mask);
    }
  }

  bool driver_level() override
  {
    std::uint8_t mask =
        static_cast<std::uint8_t>(1U << m_pin);

    // Read actual pin state
    return (P2->IN & mask) != 0;
  }

  std::uint8_t m_pin;
};


class msp432_input_pin : public lab1::input_pin
{
public:
  msp432_input_pin(std::uint8_t p_pin)
      : m_pin(p_pin)
  {
  }

private:
  bool driver_configure(settings const& p_settings) override
  {
    std::uint8_t mask =
        static_cast<std::uint8_t>(1U << m_pin);

    // Select normal GPIO mode
    P1->SEL0 &= static_cast<std::uint8_t>(~mask);
    P1->SEL1 &= static_cast<std::uint8_t>(~mask);

    // Configure pin as input
    P1->DIR &= static_cast<std::uint8_t>(~mask);

    // Configure resistor
    if (p_settings.resistor == lab1::pin_resistor::pull_up) {
      // Enable resistor
      P1->REN |= mask;

      // Select pull-up
      P1->OUT |= mask;
    }
    else if (p_settings.resistor == lab1::pin_resistor::pull_down) {
      // Enable resistor
      P1->REN |= mask;

      // Select pull-down
      P1->OUT &= static_cast<std::uint8_t>(~mask);
    }
    else {
      // Disable resistor
      P1->REN &= static_cast<std::uint8_t>(~mask);
    }

    return true;
  }

  bool driver_level() override
  {
    std::uint8_t mask =
        static_cast<std::uint8_t>(1U << m_pin);

    return (P1->IN & mask) != 0;
  }

  std::uint8_t m_pin;
};


int main()
{
  // Stop watchdog timer
  MAP_WDT_A_holdTimer();

  // RGB LED
  // Red   = P2.0
  // Green = P2.1
  // Blue  = P2.2
  msp432_output_pin red(0);
  msp432_output_pin green(1);
  msp432_output_pin blue(2);

  // Buttons
  // S1 = P1.1
  // S2 = P1.4
  msp432_input_pin s1(1);
  msp432_input_pin s2(4);

  // Output settings
  lab1::output_pin::settings output_settings;

  red.configure(output_settings);
  green.configure(output_settings);
  blue.configure(output_settings);

  // Input settings
  lab1::input_pin::settings input_settings;
  input_settings.resistor = lab1::pin_resistor::pull_up;

  s1.configure(input_settings);
  s2.configure(input_settings);

  while (true) {
    // Buttons use pull-ups:
    //
    // released = HIGH  = true
    // pressed  = LOW   = false

    bool s1_pressed = !s1.level();
    bool s2_pressed = !s2.level();

    if (s1_pressed && s2_pressed) {
      // Both buttons -> BLUE
      red.level(true);
      green.level(true);
      blue.level(true);
    }
    else if (s1_pressed) {
      // S1 -> RED
      red.level(true);
      green.level(false);
      blue.level(false);
    }
    else if (s2_pressed) {
      // S2 -> GREEN
      red.level(false);
      green.level(true);
      blue.level(false);
    }
    else {
      // No buttons -> LED off
      red.level(false);
      green.level(false);
      blue.level(false);
    }
  }
}
