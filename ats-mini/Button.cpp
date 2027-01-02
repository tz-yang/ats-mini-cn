#include "Common.h"
#include "Button.h"

ButtonTracker::ButtonTracker() {
  reset();
}

void ButtonTracker::reset() {
  lastState = false;
  lastStableState = false;
  longPressReported = false;
  clickPending = false;
  lastDebounceTime = millis();
  pressStartTime = 0;
  clickPendingTime = 0;
}

void ButtonTracker::cancelPendingClick() {
  clickPending = false;
}

ButtonTracker::State ButtonTracker::update(bool currentState, unsigned int debounceInterval) {
  unsigned long now = millis();
  State result = {false, false, false, false};

  // A single click is only confirmed once no second click arrives in time.
  if (clickPending && (now - clickPendingTime) >= DOUBLE_CLICK_INTERVAL) {
    clickPending = false;
    result.wasClicked = true;
  }

  // Debounce logic
  if (currentState != lastState) {
    lastDebounceTime = now;
    lastState = currentState;
  }

  // Check if debounce period has passed
  if ((now - lastDebounceTime) >= debounceInterval) {
    // Only consider state change if it's different from stable state
    if (currentState != lastStableState) {
      lastStableState = currentState;

      if (currentState) {
        pressStartTime = now;
        longPressReported = false;
      } else if ((now - pressStartTime) < LONG_PRESS_INTERVAL) {
        if (clickPending) {
          clickPending = false;
          result.wasClicked = false;
          result.wasDoubleClicked = true;
        } else {
          clickPending = true;
          clickPendingTime = now;
        }
      }
    }
  }

  // Update current pressed state
  result.isPressed = lastStableState;

  // A long press is reported once, while the button is still held
  if (result.isPressed && !longPressReported &&
      (now - pressStartTime) >= LONG_PRESS_INTERVAL) {
    longPressReported = true;
    clickPending = false;
    result.wasClicked = false;
    result.isLongPressed = true;
  }
  return result;
}
