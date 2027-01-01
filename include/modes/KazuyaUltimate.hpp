#ifndef _MODES_KAZUYA_ULTIMATE_HPP
#define _MODES_KAZUYA_ULTIMATE_HPP

#include "core/ControllerMode.hpp"
#include "core/state.hpp"

class KazuyaUltimate : public ControllerMode {
  public:
    KazuyaUltimate();

  protected:
    void UpdateDigitalOutputs(const InputState &inputs, OutputState &outputs);
    void UpdateAnalogOutputs(const InputState &inputs, OutputState &outputs);
};

#endif
