// Fork-only (jeffborg/tesla-ble): ChargeState fields 191/194 added by
// scripts/fork/apply_patches.py must decode instead of being dropped as unknown.
#include <pb_decode.h>
#include <vehicle.pb.h>

#include <gtest/gtest.h>

#include <cstdint>

namespace {

bool decode(const uint8_t *buf, size_t len, CarServer_ChargeState &out) {
  out = CarServer_ChargeState_init_default;
  pb_istream_t stream = pb_istream_from_buffer(buf, len);
  return pb_decode(&stream, CarServer_ChargeState_fields, &out);
}

}  // namespace

TEST(ForkPowerMode, DecodesLowPowerAndKeepAccessoryPower) {
  // field 191 varint = 1, field 194 varint = 0
  const uint8_t wire[] = {0xF8, 0x0B, 0x01, 0x90, 0x0C, 0x00};
  CarServer_ChargeState cs;
  ASSERT_TRUE(decode(wire, sizeof(wire), cs));
  EXPECT_EQ(cs.which_optional_low_power_mode, CarServer_ChargeState_low_power_mode_tag);
  EXPECT_TRUE(cs.optional_low_power_mode.low_power_mode);
  EXPECT_EQ(cs.which_optional_keep_accessory_power_mode, CarServer_ChargeState_keep_accessory_power_mode_tag);
  EXPECT_FALSE(cs.optional_keep_accessory_power_mode.keep_accessory_power_mode);
}

TEST(ForkPowerMode, AbsentFieldsHaveNoPresence) {
  CarServer_ChargeState cs;
  ASSERT_TRUE(decode(nullptr, 0, cs));
  EXPECT_EQ(cs.which_optional_low_power_mode, 0);
  EXPECT_EQ(cs.which_optional_keep_accessory_power_mode, 0);
}
