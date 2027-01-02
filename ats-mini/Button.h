#ifndef BUTTON_H
#define BUTTON_H

#define DEBOUNCE_INTERVAL     50
#define LONG_PRESS_INTERVAL   600
#define DOUBLE_CLICK_INTERVAL 350

class ButtonTracker {
  public:
    struct State {
      bool isPressed;        // Current pressed state (after debounce)
      bool wasClicked;       // Single click, confirmed once the double-click window expires
      bool wasDoubleClicked; // Second click, confirmed once the triple-click window expires
      bool wasTripleClicked; // Third click inside the triple-click window
      bool isLongPressed;    // Reported once when the press reaches LONG_PRESS_INTERVAL
    };

  ButtonTracker();
  void reset();
  State update(bool currentState, unsigned int debounceInterval = DEBOUNCE_INTERVAL);

  private:
    bool lastState; // Last raw input state
    bool lastStableState; // Last debounced state
    bool longPressReported; // Long press already reported for this press
    bool clickPending; // Release seen, waiting for a possible second click
    bool doublePending; // Second click seen, waiting for a possible third click
    unsigned long lastDebounceTime;
    unsigned long pressStartTime;
    unsigned long clickPendingTime;
    unsigned long doublePendingTime;
};

#endif
