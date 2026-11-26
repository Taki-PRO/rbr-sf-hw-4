/**
 * @file main.cpp
 * @author Takshil Bulchandani
 * @brief Homework 4.2: button-controlled Blinky
 * @details Blinks LED_BUILTIN with a cycle time and duty rate set by 3 buttons:
 * BUTTON_1 adds 100 ms to the cycle, BUTTON_2 removes 100 ms (minimum 100 ms),
 * BUTTON_3 steps the duty rate 50% -> 75% -> 0% -> 25% -> 50%.
 * Timing uses millis() instead of delay(), so buttons are read on every loop().
 * All pins come from board.h.
 * @version 1.0.0
 * @date 2026-11-27
 *
 * @copyright Copyright (c) 2026 Red Bird Racing
 */

#include <Arduino.h>
#include "board.h"

const unsigned long CYCLE_STEP_MS = 100; // change per BUTTON_1 / BUTTON_2 press
const unsigned long MIN_CYCLE_MS = 100;  // cycle time never goes below this
const unsigned int DUTY_STEP_PERCENT = 25; // change per BUTTON_3 press

unsigned long cycleTimeMs = 1000; // on + off time
unsigned int dutyPercent = 50;    // share of the cycle the LED is on
unsigned long cycleStartMs = 0;   // millis() when the current cycle started

// What each button read on the previous loop(), to detect new presses
bool lastButton1 = false;
bool lastButton2 = false;
bool lastButton3 = false;

/**
 * @brief Returns true only on the loop where a button goes from released to pressed.
 * @param pin Button pin from board.h
 * @param lastPressed The button's state from the previous loop(), updated here
 */
bool justPressed(uint8_t pin, bool &lastPressed)
{
  bool pressed = (digitalRead(pin) == BUTTON_ACTIVE);
  bool risingEdge = pressed && !lastPressed;
  lastPressed = pressed;
  return risingEdge;
}

void setup()
{
  pinMode(LED_BUILTIN, OUTPUT);
  pinMode(BUTTON_1, BUTTON_MODE);
  pinMode(BUTTON_2, BUTTON_MODE);
  pinMode(BUTTON_3, BUTTON_MODE);
  cycleStartMs = millis();
}

void loop()
{
  // === Inputs ===
  if (justPressed(BUTTON_1, lastButton1))
  {
    cycleTimeMs += CYCLE_STEP_MS;
  }
  if (justPressed(BUTTON_2, lastButton2) && cycleTimeMs >= MIN_CYCLE_MS + CYCLE_STEP_MS)
  {
    cycleTimeMs -= CYCLE_STEP_MS;
  }
  if (justPressed(BUTTON_3, lastButton3))
  {
    dutyPercent = (dutyPercent + DUTY_STEP_PERCENT) % 100;
  }

  // === Process ===
  unsigned long now = millis();
  if (now - cycleStartMs >= cycleTimeMs)
  {
    cycleStartMs = now; // start a new cycle
  }
  unsigned long onTimeMs = cycleTimeMs * dutyPercent / 100;
  bool ledOn = (now - cycleStartMs) < onTimeMs; // always false at 0% duty

  // === Output ===
  digitalWrite(LED_BUILTIN, ledOn ? HIGH : LOW);
}
