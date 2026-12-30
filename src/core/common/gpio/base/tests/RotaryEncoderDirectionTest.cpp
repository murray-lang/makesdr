#include <gtest/gtest.h>

#include <string>
#include <utility>

#include <ArduinoJson.h>

#include <config/json/GpioInputLinesConfig.json.h>
#include <gpio/input/GpioInputLinesRequest.h>
#include <gpio/input/handlers/GpioTransitionHandlers.h>

// The order of an encoder's lines in the configuration sets its direction, on every platform:
// they all get their encoders from GpioLineTransitionHandlers.
namespace
{
  constexpr int FIRST_PIN = 26;   // the first to change, in every turn below
  constexpr int SECOND_PIN = 27;
  int g_levels[32];

  ResultCode
  readLevel(GpioLineMask mask, GpioLineValue* pValue)
  {
    *pValue = static_cast<GpioLineValue>(g_levels[__builtin_ctz(mask)]);
    return ResultCode::OK;
  }

  /** What one click reports, in the same physical direction each time. */
  int
  click(const std::string& lines, bool activeHigh)
  {
    JsonDocument json;
    const std::string text = R"({"direction": "input", "rotaryEncoder": true, "lines": )" + lines
      + R"(, "activeHigh": )" + (activeHigh ? "true}" : "false}");
    EXPECT_FALSE(deserializeJson(json, text));
    Config::GpioInputLines::Fields config;
    EXPECT_EQ(Config::GpioInputLines::fromJson(json.as<JsonVariantConst>(), config), ResultCode::OK);

    GpioInputLines configured;
    EXPECT_EQ(configured.configureLines(config), ResultCode::OK);
    GpioInputLines inputLines;
    inputLines = std::move(configured); // as happens to a control source's inputs

    GpioLineEventCallback callback;
    GpioInputLinesRequest request(inputLines, callback);
    request.lineReader = readLevel;
    GpioLineTransitionHandlers handlers;
    EXPECT_NE(handlers.addTransitionHandler(inputLines.getLines(), &request), nullptr);

    const int rest = activeHigh ? 0 : 1;
    g_levels[FIRST_PIN] = g_levels[SECOND_PIN] = rest;
    int total = 0;
    for (const auto& [pin, level] : { std::pair{ FIRST_PIN, !rest }, { SECOND_PIN, !rest },
                                      { FIRST_PIN, rest }, { SECOND_PIN, rest } }) {
      g_levels[pin] = level;
      const GpioLineMask mask = GpioLineMask{1} << pin;
      GpioLineEvent event{};
      if (handlers.getTransitionHandler(mask)->handleLineTransition(mask, 0, &event)) {
        total += event.value;
      }
    }
    return total;
  }
}

TEST(RotaryEncoderDirection, FollowsConfiguredLineOrder)
{
  for (const bool activeHigh : { true, false }) {
    EXPECT_EQ(click("[26, 27]", activeHigh), -1) << "activeHigh " << activeHigh;
    EXPECT_EQ(click("[27, 26]", activeHigh), +1) << "activeHigh " << activeHigh;
  }
}
