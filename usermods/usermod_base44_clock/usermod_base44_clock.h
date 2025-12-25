#pragma once

#include "wled.h"

class UsermodBase44Clock : public Usermod {
public:
  static constexpr uint16_t ID = 0xB44C; // unique ID (hex, arbitrary)

  uint16_t getId() override { return ID; }

  void setup() override;
  void loop() override;
};
