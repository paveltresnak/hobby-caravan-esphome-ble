#pragma once

#ifdef USE_ESP32
#include "esphome/components/fendt_caravan/caravan_device_component.h"
#include "esphome/components/fendt_caravan/fendt_caravan.h"
#include "esphome/components/text_sensor/text_sensor.h"
#include "esphome/components/fendt_caravan/variable.h"
#include "esphome/components/sensor/sensor.h"
#include "esphome/components/switch/switch.h"
#include "esphome/core/string_ref.h"
#include "esphome/core/component.h"
#include "esphome/core/log.h"
#include "device_decoders.h"
#include "device_commands.h"
#include <functional>

namespace esphome::fendt_caravan {

class ControlUnitDeviceSensor : public CaravanDeviceComponent, public sensor::Sensor, public Parented<FendtCaravan> {
 public:
  void setup() override;
  void dump_config() override;
  void on_state_change_command(const std::string &tag, const std::string &command) override;
  SUB_SWITCH(main_switch);
  SUB_SENSOR(temp_in);
  SUB_SENSOR(temp_out);
  SUB_TEXT_SENSOR(power_status);
  SUB_TEXT_SENSOR(software_version);
  SUB_TEXT_SENSOR(truma_air);
  SUB_TEXT_SENSOR(truma_water);
  SUB_SWITCH(all_lights);
  SUB_SWITCH(floor_heater);
  SUB_SWITCH(kueche);
  SUB_SWITCH(aussen);
  SUB_SWITCH(amb1);
  SUB_SWITCH(amb2);
  SUB_SWITCH(amb3);
  SUB_SWITCH(fridge);
  SUB_SWITCH(therme);
  SUB_SWITCH(dusche);
  SUB_SWITCH(wasch);
  SUB_SWITCH(kueche2);
  SUB_SWITCH(zusatzl);
  SUB_SWITCH(zusatzr);
  // LIGHT_DECKE (540 KMFE): the variable is created by the switch itself, as for any key_name
  SUB_SWITCH(decke);
  SUB_SENSOR(batt_voltage);
  SUB_SENSOR(batt_current);
  SUB_SENSOR(batt_soc);
  SUB_SENSOR(batt_remaining);
  SUB_SENSOR(batt_temp);
  SUB_SENSOR(water_level);
  SUB_SENSOR(fridge_temp);
  SUB_SENSOR(fridge_source);
  SUB_SENSOR(truma_air_target);
  SUB_SENSOR(truma_water_target);
  SUB_SENSOR(truma_mm);
  SUB_SENSOR(truma_error);

 protected:
  void on_data_decoded(IVariable *variable) override;
};
}  // namespace esphome::fendt_caravan
#endif
